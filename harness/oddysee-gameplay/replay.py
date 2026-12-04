"""Record or repeat a native Oddysee run in private stages."""

import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import tempfile
import time
import uuid
from contextlib import ExitStack

import run


STATE = re.compile(
    r"AO replay state step=(\d+) epoch=(\d+) frame=(\d+) "
    r"camera=(-?\d+)/(-?\d+)/(-?\d+) abe=(-?\d+),(-?\d+),(-?\d+) modal=(-?\d+)"
)
COMPLETE = re.compile(r"AO replay complete step=(\d+)")
DIVERGENCE = re.compile(r"AO replay divergence step=(\d+) byte=(\d+): ([^\r\n]+)")
IGNORED_KEY = re.compile(r"AO replay ignored live key scancode=(\d+)")
FIELDS = ("step", "epoch", "frame", "level", "path", "camera", "x", "y", "health", "modal")


def observe(stage, name, code, seconds):
    log_path = stage / "game.log"
    log = log_path.read_text(encoding="utf-8", errors="replace")
    state = [dict(zip(FIELDS, map(int, match.groups()))) for match in STATE.finditer(log)]
    complete = COMPLETE.search(log)
    divergence = DIVERGENCE.search(log)
    result = {
        "name": name, "stage": str(stage), "exit_code": code, "seconds": round(seconds, 3),
        "log_sha256": run.sha256(log_path), "state": state,
        "complete_step": int(complete[1]) if complete else None,
        "ignored_keys": [int(match) for match in IGNORED_KEY.findall(log)],
        "profile_events": run.read_events(stage / "ao-test-state.jsonl"),
    }
    if divergence:
        result["divergence"] = {"step": int(divergence[1]), "byte": int(divergence[2]), "reason": divergence[3]}
    return result


def check_expectations(state, expectations):
    matched = []
    position = 0
    for expected in expectations:
        label = expected["name"]
        fields = {key: value for key, value in expected.items() if key != "name"}
        if not fields or fields.keys() - FIELDS:
            raise ValueError(f"invalid state expectation {label!r}")
        while position < len(state):
            sample = state[position]
            position += 1
            if all(sample[key] == value for key, value in fields.items()):
                matched.append({"name": label, **sample})
                break
        else:
            raise run.CheckFailed(f"missing ordered checkpoint {label!r}")
    return matched


def finish_process(process):
    if process.poll() is None:
        process.terminate()
        try:
            process.wait(timeout=10)
        except subprocess.TimeoutExpired:
            process.kill()
            process.wait(timeout=10)


def send_test_keys(pid):
    """Post Escape and F6 only to the test process's SDL playback window."""
    import ctypes
    from ctypes import wintypes

    user32 = ctypes.WinDLL("user32", use_last_error=True)
    enum_callback = ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
    user32.EnumWindows.argtypes = (enum_callback, wintypes.LPARAM)
    user32.GetWindowThreadProcessId.argtypes = (wintypes.HWND, ctypes.POINTER(wintypes.DWORD))
    user32.GetWindowTextW.argtypes = (wintypes.HWND, wintypes.LPWSTR, ctypes.c_int)
    user32.PostMessageW.argtypes = (wintypes.HWND, wintypes.UINT, wintypes.WPARAM, wintypes.LPARAM)
    windows = []

    @enum_callback
    def find_window(hwnd, _):
        window_pid = wintypes.DWORD()
        user32.GetWindowThreadProcessId(hwnd, ctypes.byref(window_pid))
        if window_pid.value == pid:
            title = ctypes.create_unicode_buffer(256)
            user32.GetWindowTextW(hwnd, title, len(title))
            if "[AutoPlay]" in title.value:
                windows.append(hwnd)
        return True

    user32.EnumWindows(find_window, 0)
    if not windows:
        return False
    if len(windows) != 1:
        raise run.CheckFailed("multiple SDL playback windows for one test process")
    for vk, scancode in ((0x1B, 0x01), (0x75, 0x40)):
        payload = (scancode << 16) | 1
        if not user32.PostMessageW(windows[0], 0x0100, vk, payload):
            raise ctypes.WinError(ctypes.get_last_error())
        if not user32.PostMessageW(windows[0], 0x0101, vk, payload | 0xC0000000):
            raise ctypes.WinError(ctypes.get_last_error())
    return True


def execute(stages, timeout, report, exercise_keyboard=False):
    with ExitStack() as cleanup:
        running = []
        for name, stage, arguments in stages:
            with (stage / "game.log").open("wb") as log:
                process = subprocess.Popen(arguments, cwd=stage, stdout=log, stderr=subprocess.STDOUT)
            cleanup.callback(finish_process, process)
            running.append((name, stage, process, time.monotonic()))
        timed_out = []
        keys_posted = False
        while running:
            if not report["overlap_observed"]:
                active = sum(process.poll() is None and (stage / "ao-test-state.jsonl").is_file()
                             for _, stage, process, _ in running)
                report["overlap_observed"] = active >= 2
            for case in running[:]:
                name, stage, process, started = case
                code = process.poll()
                seconds = time.monotonic() - started
                if code is None and seconds < timeout:
                    if exercise_keyboard and name == "repeat" and not keys_posted:
                        keys_posted = send_test_keys(process.pid)
                    continue
                if code is None:
                    timed_out.append(name)
                    finish_process(process)
                result = observe(stage, name, process.returncode, seconds)
                result["timed_out"] = name in timed_out
                report["runs"].append(result)
                running.remove(case)
            if running:
                time.sleep(0.1)
        if timed_out:
            raise run.CheckFailed(f"timeout in {', '.join(timed_out)}")
        if exercise_keyboard and not keys_posted:
            raise run.CheckFailed("could not send test keys to the replay window")


def run_replays(args, report):
    stock = run.stock_manifest(args.game_data)
    converted = args.converted_from / "relive_data" / "ao"
    if not {"s1.lvl", "r1.lvl"} <= stock.keys() or stock != run.stock_manifest(args.converted_from):
        raise ValueError("stock inputs must match the conversion source")
    if not (converted / "data_version.json").is_file():
        raise ValueError("a completed Oddysee conversion is required")
    if args.fixture and args.fixture.suffix.lower() not in {".sav", ".json"}:
        raise ValueError("the named fixture must be a .sav or .json file")
    if args.record_only and not args.keys:
        raise ValueError("--record-only requires --keys")
    if args.record_only and (args.probe_keyboard or args.probe_divergence):
        raise ValueError("playback probes require replay")
    if args.timeout <= 0:
        raise ValueError("--timeout must be positive")

    dll = args.executable.with_name("SDL3.dll")
    conversion_hashes = run.converted_manifest(converted)
    source_revision = subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=run.REPO, text=True).strip()
    diff = subprocess.check_output(
        ["git", "diff", "--no-ext-diff", "--ignore-submodules=all", "--binary", "HEAD"], cwd=run.REPO,
    )
    report.update(
        profile=args.profile, stock_game_data=stock, source_revision=source_revision,
        tracked_diff_sha256=hashlib.sha256(diff).hexdigest(),
        converted_manifest_sha256=hashlib.sha256(json.dumps(conversion_hashes, sort_keys=True).encode()).hexdigest(),
        executable_sha256=run.sha256(args.executable), sdl3_sha256=run.sha256(dll),
        fixture_sha256=run.sha256(args.fixture) if args.fixture else None,
        key_script_sha256=run.sha256(args.keys) if args.keys else None,
        video_driver=os.environ.get("SDL_VIDEODRIVER", "default"),
        audio_driver=os.environ.get("SDL_AUDIODRIVER", "default"),
        model_calls=0,
    )
    args.stage_root.mkdir(parents=True, exist_ok=True)

    def prepare(name, fps):
        stage = run.stage_playtest(args.game_data, args.stage_root)
        if stage.parent != args.stage_root or run.stock_manifest(stage) != stock:
            raise run.CheckFailed("staged game data differs from the stock source")
        seed = stage / "relive_data" / "ao"
        shutil.copytree(converted, seed)
        if run.converted_manifest(seed) != conversion_hashes:
            raise run.CheckFailed("staged conversion differs from the selected seed")
        command = [str(args.executable), "AO", f"-ao_test_profile={args.profile}", f"-max_fps={fps}"]
        if args.fixture:
            target = stage / ("harness-fixture" + args.fixture.suffix.lower())
            shutil.copyfile(args.fixture, target)
            if run.sha256(target) != report["fixture_sha256"]:
                raise run.CheckFailed("staged named save differs from the fixture source")
            command.append("-ao_test_restore")
        (stage / "relive.ini").write_text("[Control]\ncontroller = Keyboard\n", encoding="utf-8")
        return name, stage, command

    recording = args.recording
    expectations = []
    if args.expectations:
        report["expectations_sha256"] = run.sha256(args.expectations)
        expectations = json.loads(args.expectations.read_text(encoding="utf-8"))
    end_step = None
    if args.keys:
        end_step = json.loads(args.keys.read_text(encoding="utf-8"))["end_step"]
        record = prepare("capture", 30)
        recording = record[1] / "segment.ao"
        record[2].extend([f"-record={recording}", f"-ao_test_input={args.keys}"])
        execute([record], args.timeout, report)
        verify_run(report["runs"][-1], args, expectations, end_step)
    report["recording"] = str(recording)
    report["recording_sha256"] = run.sha256(recording)
    if args.record_only:
        check_build(args, dll, report)
        return

    repeats = [prepare(name, fps) for name, fps in (("normal", 30), ("repeat", 30), ("accelerated", 0))]
    for _, stage, command in repeats:
        copy = stage / "segment.ao"
        shutil.copyfile(recording, copy)
        if run.sha256(copy) != report["recording_sha256"]:
            raise run.CheckFailed("staged replay differs from the recording")
        command.append(f"-play={copy}")
    execute(repeats, args.timeout, report, args.probe_keyboard)
    if not report["overlap_observed"]:
        raise run.CheckFailed("did not observe simultaneously running replay instances")
    reference = report["runs"][0]
    for result in report["runs"]:
        verify_run(result, args, expectations, end_step)
        if (result["state"], result["complete_step"]) != (reference["state"], reference["complete_step"]):
            raise run.CheckFailed(f"{result['name']} runtime state differs from {reference['name']}")
    durations = {result["name"]: result["seconds"] for result in report["runs"]}
    report["measured_acceleration"] = round(durations["normal"] / durations["accelerated"], 2)
    if args.probe_keyboard:
        received = next(result["ignored_keys"] for result in report["runs"] if result["name"] == "repeat")
        if not {41, 63} <= set(received):
            raise run.CheckFailed("SDL did not report ignoring both posted Escape and F6 keyboard messages")
        report["keyboard_isolation"] = "Windows keyboard messages ignored by the targeted replay"
    if args.probe_divergence:
        negative = prepare("intentional_divergence", 0)
        changed = bytearray(recording.read_bytes())
        # ReplayState is the first harness gameplay state and starts with the world frame.
        marker = changed.find(struct.pack("<I", 0x99445101))
        if marker < 0 or marker + 36 > len(changed):
            raise ValueError("the recording has no complete gameplay state to mutate")
        changed[marker + 4] ^= 1
        corrupt = negative[1] / "changed-frame.ao"
        corrupt.write_bytes(changed)
        negative[2].append(f"-play={corrupt}")
        execute([negative], args.timeout, report)
        observed = report["runs"][-1]
        if (observed["exit_code"] == 0 or observed.get("divergence") !=
                {"step": 2, "byte": marker + 36, "reason": "gameplay state differs"}):
            raise run.CheckFailed("mutated first gameplay state did not report the expected divergence")
        observed["expected_failure"] = True
    check_build(args, dll, report)


def check_build(args, dll, report):
    if run.sha256(args.executable) != report["executable_sha256"] or run.sha256(dll) != report["sdl3_sha256"]:
        raise run.CheckFailed("build changed during replay")


def verify_run(result, args, expectations, end_step=None):
    events = run.verify_event_profiles(result["profile_events"], args.profile)
    if result["exit_code"] or not result["complete_step"] or not result["state"]:
        detail = result.get("divergence", {}).get("reason") or f"exit {result['exit_code']} without complete replay evidence"
        raise run.CheckFailed(f"{result['name']}: {detail}")
    if end_step is not None and result["complete_step"] != end_step:
        raise run.CheckFailed(f"{result['name']} completed at step {result['complete_step']}, expected {end_step}")
    if "startup" not in events or (args.fixture and events.get("named_restore", {}).get("checkpoint") is not True):
        raise run.CheckFailed(f"{result['name']} failed profile or fixture readback")
    result["checkpoints"] = check_expectations(result["state"], expectations)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--executable", required=True, type=Path)
    parser.add_argument("--game-data", required=True, type=Path)
    parser.add_argument("--converted-from", required=True, type=Path)
    parser.add_argument("--profile", choices=run.PROFILES, required=True)
    parser.add_argument("--fixture", type=Path)
    source = parser.add_mutually_exclusive_group(required=True)
    source.add_argument("--keys", type=Path)
    source.add_argument("--recording", type=Path)
    parser.add_argument("--record-only", action="store_true")
    parser.add_argument("--expectations", type=Path)
    parser.add_argument("--probe-keyboard", action="store_true", help="Post live Windows keyboard messages to one playback")
    parser.add_argument("--probe-divergence", action="store_true", help="Check that an altered first gameplay state fails")
    parser.add_argument("--timeout", type=float, default=120)
    parser.add_argument("--stage-root", type=Path, default=Path(tempfile.gettempdir()) / "relive-oddysee-replays")
    args = parser.parse_args()
    for name, value in vars(args).items():
        if isinstance(value, Path):
            setattr(args, name, value.resolve())
    output = run.MODULE / "runs" / f"replay-{uuid.uuid4().hex}"
    output.mkdir(parents=True)
    report = {"schema": 1, "runs": [], "overlap_observed": False}
    try:
        run_replays(args, report)
        code, reason = 0, "recorded native segment" if args.record_only else "repeated native segment"
    except run.CheckFailed as error:
        code, reason = 1, str(error)
    except (OSError, ValueError, KeyError, TypeError, subprocess.SubprocessError) as error:
        code, reason = 3, str(error)
    except KeyboardInterrupt:
        code, reason = 130, "interrupted"
    report.update(exit_code=code, reason=reason)
    path = output / "report.json"
    path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    print(f"{'PASS' if code == 0 else 'FAIL'} {reason} ({path})")
    return code


if __name__ == "__main__":
    raise SystemExit(main())
