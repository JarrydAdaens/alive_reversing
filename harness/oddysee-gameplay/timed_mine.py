"""Build a temporary instrumented executable for the Paramonia mine regression."""
import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import time
import uuid

import run

MODULE = Path(__file__).resolve().parent
REPO = MODULE.parents[1]


def build(destination):
    engine = REPO / "Source/relive_lib/Engine.cpp"
    original = engine.read_bytes()
    game_input = REPO / "Source/AliveLibAE/Input.cpp"
    input_source = game_input.read_bytes()
    focus = b"if (SDL_GetKeyboardFocus())"
    if input_source.count(focus) != 1:
        raise ValueError("Fixture input focus insertion point does not match")
    # Use the original binding table while testing in a window without OS focus.
    input_fixture = input_source.replace(focus, b'if (SDL_GetKeyboardFocus() || SDL_getenv("RELIVE_TIMED_MINE_FIXTURE"))')
    newline = b"\r\n" if b"\r\n" in original else b"\n"
    start = b"u32 sGnFrame = 0;"
    loop = b"        RunFrame(map);" + newline + b"    } // Main loop end"
    if original.count(start) != 1 or original.count(loop) != 1:
        raise ValueError("Fixture insertion points do not match the engine")
    include = b'#include "../../harness/oddysee-gameplay/timed_mine_fixture.hpp"'
    hook = newline.join([
        b"        if (mFrameStage == FrameStage::eBegin && !map.DirectCameraChangePending() && TimedMineFixture(map))",
        b"        {",
        b"            break;",
        b"        }",
        b"",
    ])
    instrumented = original.replace(start, include + newline * 2 + start).replace(loop, hook + loop)
    destination.mkdir(parents=True)
    build_input = {
        "source_revision": subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=REPO, text=True).strip(),
        "abe_source": run.sha256(REPO / "Source/AliveLibAO/Abe.cpp"),
        "fixture_header": run.sha256(MODULE / "timed_mine_fixture.hpp"),
    }
    (destination / "fixture-build.json").write_text(json.dumps(build_input, indent=2), encoding="utf-8")
    (destination / "Engine.cpp.original").write_bytes(original)
    (destination / "Input.cpp.original").write_bytes(input_source)
    try:
        engine.write_bytes(instrumented)
        game_input.write_bytes(input_fixture)
        subprocess.run(
            ["cmake", "--build", "build", "--config", "Debug", "--target", "relive", "--parallel", "4"],
            cwd=REPO, check=True,
        )
        build_dir = REPO / "build/Source/relive/Debug"
        for name in ("relive.exe", "SDL3.dll"):
            target = destination / name
            shutil.copyfile(build_dir / name, target)
            print(f"{name} SHA-256 {run.sha256(target)}")
    finally:
        for source, injected, backup in (
            (engine, instrumented, original), (game_input, input_fixture, input_source)
        ):
            current = source.read_bytes()
            if current == injected:
                source.write_bytes(backup)
            elif current != backup:
                raise RuntimeError(f"Unexpected concurrent change; originals saved in {destination}")


def make_fixture(template, output):
    save = json.loads(template.read_text(encoding="utf-8"))
    save.update(
        abe_continue_point_camera=3,
        abe_continue_point_path=1,
        abe_continue_point_level="forest",
        abe_continue_point_top_left={"x": 2461, "y": 786},
        abe_continue_point_bottom_right={"x": 2473, "y": 808},
        abe_current_frame=0,
        abe_current_motion="idle",
        abe_flip_x=0,
        abe_health={"fp_value": 65536},
        abe_xpos=2467,
        abe_ypos=798,
        current_camera=3,
        current_level="forest",
        current_path=1,
        controlling_elum=0,
        elum_exists=0,
    )
    save.pop("mod_timeline", None)
    save.pop("world", None)
    output.write_text(json.dumps(save), encoding="utf-8")



def observe(executable, game_data, converted_from, template, expected):
    stamp = uuid.uuid4().hex
    output = MODULE / "runs" / f"timed-mine-{stamp}"
    output.mkdir(parents=True)
    queue = [
        {
            "case": "reported-timed-bomb",
            "status": "blocked",
            "reason": "The original report has no level, camera or trigger details.",
        },
        {"case": "paramonia-stock-mine", "status": "not run"},
    ]
    case = queue[1]
    report = {"schema": 1, "profile": "all-mods", "queue": queue, "expected": expected}
    stage_root = Path(tempfile.gettempdir()) / "relive-timed-mine"
    try:
        data = run.stock_manifest(game_data)
        if not {"s1.lvl", "r1.lvl"} <= data.keys() or data != run.stock_manifest(converted_from):
            raise ValueError("Seed and source stock file manifests must match")
        converted = converted_from / "relive_data/ao"
        if not (converted / "data_version.json").is_file():
            raise ValueError("Seed must contain a completed Oddysee conversion")
        stage = run.stage_playtest(game_data, stage_root)
        if stage.parent != stage_root.resolve() or run.stock_manifest(stage) != data:
            raise ValueError("Unexpected stage directory or stock files")
        shutil.copytree(converted, stage / "relive_data/ao")
        converted_files = run.converted_manifest(stage / "relive_data/ao")
        if converted_files != run.converted_manifest(converted):
            raise ValueError("Staged conversion differs from its source")
        fixture = stage / "harness-fixture.json"
        make_fixture(template, fixture)
        dll = executable.with_name("SDL3.dll")
        report.update(
            stage=str(stage), build=run.sha256(executable), sdl3=run.sha256(dll),
            authored_data=data, converted_files=converted_files, fixture=run.sha256(fixture),
        )
        if executable.with_name("fixture-build.json").exists():
            report["build_input"] = json.loads(executable.with_name("fixture-build.json").read_text())
        capture_path = stage / "timed-mine-trace.txt"
        stdout = output / "game.log"
        arguments = [str(executable), "AO", "-ao_test_profile=all-mods", "-ao_test_restore", "-max_fps=120"]
        env = dict(os.environ, RELIVE_TIMED_MINE_FIXTURE="1", SDL_AUDIODRIVER="dummy")
        case["command"] = arguments
        case["video_driver"] = env.get("SDL_VIDEODRIVER", "default")
        with stdout.open("wb") as log:
            process = subprocess.Popen(arguments, cwd=stage, env=env, stdout=log,
                                       stderr=subprocess.STDOUT, creationflags=subprocess.CREATE_NO_WINDOW)
            deadline = time.monotonic() + 30
            try:
                fatal = ""
                while time.monotonic() < deadline:
                    log_lines = stdout.read_text(encoding="utf-8", errors="replace").splitlines()
                    fatal = next((line for line in log_lines if "[ALIVE_FATAL]" in line), "")
                    if fatal or process.poll() is not None:
                        break
                    time.sleep(0.2)
                else:
                    case["reason"] = "Timed out waiting for a game result."
            finally:
                if process.poll() is None:
                    process.terminate()
                case["exit_code"] = process.wait(timeout=10)

        artifacts = [stdout]
        for name in ("timed-mine-trace.txt", "before-contact.bmp", "explosion.bmp", "ao-test-state.jsonl"):
            artifact = stage / name
            if artifact.is_file():
                archived = output / name
                shutil.copyfile(artifact, archived)
                artifacts.append(archived)
        case["artifacts"] = {entry.name: run.sha256(entry) for entry in artifacts}
        trace = capture_path.read_text() if capture_path.is_file() else ""
        if "slap " in trace and "Expected type 7145" in fatal and "got 7074" in fatal:
            case.update(status="failed", reason=fatal)
        elif "RESULT pass" in trace and not fatal and case["exit_code"] == 0:
            case.update(status="passed", reason="Armed, detonated on schedule and continued alive.")
        else:
            case.update(status="inconclusive", reason=fatal or case.get("reason", "Expected gameplay evidence was absent."))
    except (OSError, ValueError, subprocess.SubprocessError) as error:
        case.update(status="inconclusive", reason=str(error))
    report_file = output / "report.json"
    report_file.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    print(f'{case["status"]}: {case.get("reason", "")} ({report_file})')
    return int(case["status"] != expected)

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    builder = commands.add_parser("build")
    builder.add_argument("destination", type=Path)
    fixture = commands.add_parser("make-fixture")
    fixture.add_argument("template", type=Path)
    fixture.add_argument("output", type=Path)
    observer = commands.add_parser("observe")
    observer.add_argument("executable", type=Path)
    observer.add_argument("game_data", type=Path)
    observer.add_argument("converted_from", type=Path)
    observer.add_argument("template", type=Path)
    observer.add_argument("--expected", choices=("passed", "failed"), default="passed")
    args = parser.parse_args()
    if args.command == "build":
        build(args.destination.resolve())
    elif args.command == "make-fixture":
        make_fixture(args.template, args.output)
    else:
        raise SystemExit(observe(args.executable.resolve(), args.game_data.resolve(),
                                 args.converted_from.resolve(), args.template.resolve(), args.expected))
