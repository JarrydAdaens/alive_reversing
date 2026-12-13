"""Launch two isolated Oddysee profiles and verify engine readback."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import time
import uuid

MODULE = Path(__file__).resolve().parent
REPO = MODULE.parents[1]
PROFILES = {"vanilla": False, "all-mods": True}
REQUIRED_MODS = {
    "sacred_stone_checkpoints",
    "speech_command_hints",
    "mudokon_rescue_tracker",
    "controller_rumble",
    "mudokon_slap",
    "separate_chant_controls",
    "bats_can_be_killed",
    "slig_beat_on_abe",
    "input_recording",
    "manual_quiksave",
}


class CheckFailed(Exception):
    """The application failed an observed assertion."""


def sha256(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def file_manifest(root, files):
    return {path.relative_to(root).as_posix().lower(): sha256(path) for path in sorted(files)}


def stock_manifest(root):
    return file_manifest(root, [f for f in root.iterdir() if f.is_file() and f.suffix.lower() in {".lvl", ".ddv"}])


def converted_manifest(root):
    return file_manifest(root, [f for f in root.rglob("*") if f.is_file()])


def read_events(path):
    if not path.exists():
        return []
    # The last line may be mid-write. Validate it once the process flushes it.
    parts = path.read_bytes().split(b"\n")[:-1]
    return [json.loads(part) for part in parts]


def verify_event_profiles(events, profile):
    events_by_type = {event["event"]: event for event in events}
    if "fixture_load_failed" in events_by_type:
        raise CheckFailed(f"{profile} could not restore harness-fixture")
    for event in events:
        mods = event["mods"]
        if (event["schema"] != 1 or event["profile"] != profile or not REQUIRED_MODS <= mods.keys()
                or any(value is not (False if key == "input_recording" else PROFILES[profile])
                       for key, value in mods.items())):
            raise CheckFailed(f"{profile} settings differ from requested profile")
    return events_by_type


def verify_events(events, profile, expected_camera):
    events_by_type = verify_event_profiles(events, profile)
    startup = events_by_type.get("startup")
    restore = events_by_type.get("named_restore")
    if not startup or not restore:
        return False
    if restore["checkpoint"] is not True or [restore[k] for k in ("level", "path", "camera")] != expected_camera:
        raise CheckFailed(f"{profile} did not restore the expected camera and checkpoint")
    return True


def stage_playtest(game_data, stage_root):
    result = subprocess.run(
        ["powershell.exe", "-NoProfile", "-NonInteractive", "-File",
         str(REPO / "Scripts/StagePlaytest.ps1"), "-Game", "AO",
         "-GameDataDirectory", str(game_data), "-StageRoot", str(stage_root)],
        cwd=REPO, text=True, capture_output=True, check=True,
    )
    return Path(result.stdout.strip()).resolve(strict=True)


def run_profiles(args, config, report, processes):
    stock = stock_manifest(args.game_data)
    if not {"s1.lvl", "r1.lvl"} <= stock.keys():
        raise ValueError("game-data directory is missing Oddysee level assets")
    if args.fixture.suffix.lower() not in {".sav", ".json"}:
        raise ValueError("fixture must be a disposable named save with a .sav or .json extension")
    binaries = [args.executable, *sorted(args.executable.parent.glob("*.dll"))]
    build = file_manifest(args.executable.parent, binaries)
    if "sdl3.dll" not in build:
        raise ValueError("SDL3.dll must be beside the executable")
    source_revision = subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=REPO, text=True).strip()
    source_diff = subprocess.check_output(["git", "diff", "--no-ext-diff", "--binary", "HEAD"], cwd=REPO)
    fixture_hash = sha256(args.fixture)
    report.update(source_revision=source_revision, tracked_diff_sha256=hashlib.sha256(source_diff).hexdigest(),
                  supplied_build_files=build, stock_game_data=stock, fixture_sha256=fixture_hash,
                  expected_camera=args.expect_camera, video_driver=os.environ.get("SDL_VIDEODRIVER", "default"),
                  audio_driver=os.environ.get("SDL_AUDIODRIVER", "default"))
    converted = None
    if args.converted_from:
        converted = args.converted_from / "relive_data" / "ao"
        if not (converted / "data_version.json").is_file() or not (converted / "levels").is_dir():
            raise ValueError("converted-from must be an Oddysee staging directory with converted data")
        if stock_manifest(args.converted_from) != stock:
            raise ValueError("converted-from has different raw level or movie inputs")
        report["seeded_conversion_files"] = converted_manifest(converted)

    for profile, enabled in PROFILES.items():
        stage = stage_playtest(args.game_data, args.stage_root)
        subreport = {"directory": str(stage), "profile": profile}
        report["profiles"].append(subreport)
        if stage.parent != args.stage_root or stock_manifest(stage) != stock:
            raise CheckFailed(f"{profile} staged game data differs from the source")
        if converted:
            stage_conversion = stage / "relive_data" / "ao"
            shutil.copytree(converted, stage_conversion)
            if converted_manifest(stage_conversion) != report["seeded_conversion_files"]:
                raise CheckFailed(f"{profile} converted data copy differs from the selected seed")

        for binary in binaries:
            shutil.copyfile(binary, stage / binary.name)
        if file_manifest(stage, [stage / binary.name for binary in binaries]) != build:
            raise CheckFailed(f"{profile} staged build differs from the source")

        fixture = stage / ("harness-fixture" + args.fixture.suffix.lower())
        shutil.copyfile(args.fixture, fixture)
        if sha256(fixture) != fixture_hash:
            raise CheckFailed(f"{profile} restored fixture copy differs from the source")

        # Deliberately seed the opposite settings to prove runtime overrides.
        value = str(not enabled).lower()
        ini = stage / "relive.ini"
        ini.write_text("[OddyseeMods]\n" + "".join(
            f"{key} = {value}\n" for key in sorted(REQUIRED_MODS - {"manual_quiksave"})
        ), encoding="utf-8")
        settings_hash = sha256(ini)
        arguments = [str(stage / args.executable.name), "AO", f"-ao_test_profile={profile}", "-ao_test_restore"]
        subreport["arguments"] = arguments
        with (stage / "game.log").open("wb") as log:
            process = subprocess.Popen(arguments, cwd=stage, stdout=log, stderr=subprocess.STDOUT)
        processes.append(process)
        subreport["pid"] = process.pid
        deadline = time.monotonic() + config["timeout_seconds"]
        while time.monotonic() < deadline:
            subreport["events"] = read_events(stage / "ao-test-state.jsonl")
            if process.poll() is not None:
                raise CheckFailed(f"{profile} exited early with status {process.returncode}")
            if verify_events(subreport["events"], profile, args.expect_camera):
                break
            time.sleep(config["poll_seconds"])
        else:
            raise CheckFailed(f"{profile} missing launch or restore evidence before timeout")
        if sha256(ini) != settings_hash or sha256(fixture) != fixture_hash:
            raise CheckFailed(f"{profile} settings or named save changed during the check")
        subreport["settings_sha256"] = settings_hash
        subreport["fixture_sha256"] = fixture_hash
    report["overlap_observed"] = all(process.poll() is None for process in processes)
    if not report["overlap_observed"]:
        raise CheckFailed("could not observe both isolated game processes alive")
    if stock_manifest(args.game_data) != stock or sha256(args.fixture) != fixture_hash:
        raise CheckFailed("source data or fixture changed during the check")


def self_test():
    from tempfile import TemporaryDirectory

    with TemporaryDirectory() as folder:
        path = Path(folder) / "ao-test-state.jsonl"
        assert read_events(path) == []
        entry = {"schema": 1, "profile": "vanilla", "event": "startup",
                 "mods": dict.fromkeys(REQUIRED_MODS, False)}
        restored = dict(entry, event="named_restore", checkpoint=True, level=2016, path=6, camera=20)
        path.write_text(json.dumps(entry) + "\n" + json.dumps(restored), encoding="utf-8")
        assert not verify_events(read_events(path), "vanilla", [2016, 6, 20])
        with path.open("a", encoding="utf-8") as stream:
            stream.write("\n")
        assert verify_events(read_events(path), "vanilla", [2016, 6, 20])
        for key in ("separate_chant_controls", "bats_can_be_killed", "slig_beat_on_abe"):
            for mods in (dict.fromkeys(REQUIRED_MODS - {key}, False), dict(entry["mods"], **{key: True})):
                try:
                    verify_events([dict(entry, mods=mods), restored], "vanilla", [2016, 6, 20])
                except CheckFailed:
                    pass
                else:
                    raise AssertionError(f"invalid {key} readback accepted")
        try:
            verify_events(read_events(path), "all-mods", [2016, 6, 20])
        except CheckFailed:
            pass
        else:
            raise AssertionError("wrong profile accepted")
        try:
            verify_events(read_events(path), "vanilla", [2016, 6, 21])
        except CheckFailed:
            pass
        else:
            raise AssertionError("wrong restored camera accepted")
    print("PASS Oddysee profile adapter self-test")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--self-test", action="store_true")
    parser.add_argument("--executable", type=Path, default=REPO / "build/Source/relive/Debug/relive.exe")
    parser.add_argument("--game-data", type=Path)
    parser.add_argument("--fixture", type=Path)
    parser.add_argument("--expect-camera", type=int, nargs=3, metavar=("LEVEL", "PATH", "CAMERA"))
    parser.add_argument("--converted-from", type=Path, help="Optional trusted staging directory with stock conversion")
    parser.add_argument("--stage-root", type=Path, default=Path(tempfile.gettempdir()) / "relive-oddysee-playtests")
    args = parser.parse_args()
    if args.self_test:
        self_test()
        return 0
    if sys.platform != "win32" or not args.game_data or not args.fixture or not args.expect_camera:
        parser.error("use Windows and supply --game-data, --fixture, and --expect-camera")

    run_dir = MODULE / "runs" / uuid.uuid4().hex
    run_dir.mkdir(parents=True)
    report = {"schema": 1, "profiles": []}
    processes = []
    try:
        config = json.loads((MODULE / "config.json").read_text(encoding="utf-8"))
        if any(not isinstance(config.get(key), (int, float)) or config[key] <= 0
               for key in ("timeout_seconds", "poll_seconds")):
            raise ValueError("timeout and poll interval must be positive")
        for field in ("executable", "game_data", "fixture", "stage_root", "converted_from"):
            value = getattr(args, field)
            if value is not None:
                setattr(args, field, value.resolve())
        run_profiles(args, config, report, processes)
        code, reason = 0, "both profiles launched and preserved settings after named restore"
    except CheckFailed as error:
        code, reason = 1, str(error)
    except (ValueError, KeyError, OSError, subprocess.SubprocessError) as error:
        code, reason = 3, str(error)
    except KeyboardInterrupt:
        code, reason = 130, "interrupted"
    finally:
        cleanup_errors = []
        for process in processes:
            try:
                if process.poll() is None:
                    process.terminate()
                process.wait(timeout=10)
            except (OSError, subprocess.TimeoutExpired) as error:
                cleanup_errors.append({"pid": process.pid, "error": str(error)})
        if cleanup_errors:
            report["cleanup_errors"] = cleanup_errors
            if code == 0:
                code, reason = 3, "one or more game processes could not be cleaned up"
    report.update(exit_code=code, reason=reason)
    report_file = run_dir / "report.json"
    report_file.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    print(f"{'PASS' if not code else 'FAIL'} {reason} ({report_file})")
    return code


if __name__ == "__main__":
    sys.exit(main())
