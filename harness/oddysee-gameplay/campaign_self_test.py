"""Exercise the campaign queue and recovery without stock game files."""

import argparse
import json
import os
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory
import time

import campaign
import run


def synthetic(case_id, action, *, timeout=15, depends=None):
    return {"id": case_id, "kind": "_selftest", "test": action,
            "timeout_seconds": timeout, "depends_on": depends or []}


def cli(run_dir, operation, *args):
    return [sys.executable, "-B", str(campaign.SCRIPT), operation, "--run-dir", str(run_dir), *map(str, args)]


def command(run_dir, operation, *args, expected=0):
    result = subprocess.run(cli(run_dir, operation, *args), capture_output=True, text=True, timeout=35)
    assert result.returncode == expected, (result.args, result.returncode, result.stdout, result.stderr)
    return json.loads(result.stdout) if result.stdout.strip() else None


def await_state(directory, predicate):
    deadline = time.monotonic() + 10
    while time.monotonic() < deadline:
        try:
            state = campaign.read_json(directory / "state.json")
            if predicate(state):
                return state
        except (FileNotFoundError, PermissionError):
            pass
        time.sleep(0.05)
    raise AssertionError(f"supervisor did not reach expected state in {directory}")


def stage_synthetic(root):
    stock = root / "stock"
    conversion = root / "conversion"
    for folder in (stock, conversion):
        folder.mkdir()
        for name in ("s1.lvl", "r1.lvl"):
            (folder / name).write_text(f"synthetic {name}", encoding="ascii")
    version = conversion / "relive_data" / "ao" / "data_version.json"
    version.parent.mkdir(parents=True)
    version.write_text("{}", encoding="ascii")
    executable = root / "relive.exe"
    dll = root / "SDL3.dll"
    executable.write_bytes(b"synthetic executable marker, never launched")
    dll.write_bytes(b"synthetic DLL marker, never loaded")
    return {
        "schema": 1, "workers": 1, "wall_seconds": 20, "game_data": str(stock),
        "converted_from": str(conversion),
        "build": {"executable": str(executable), "sha256": run.sha256(executable), "sdl3_sha256": run.sha256(dll)},
    }


def seed(root, stage, base, cases, **overrides):
    directory = root / stage
    directory.mkdir()
    manifest = {**base, "cases": cases, **overrides}
    state = campaign.new_state(manifest, campaign.identity(manifest), directory / "workers")
    campaign.atomic_json(directory / "state.json", state)
    return directory


def lifecycle(root, base):
    long_case_id = "independent-" + "x" * 52
    cases = [
        synthetic("crash", "crash"),
        synthetic("downstream", "pass", depends=["crash"]),
        synthetic(long_case_id, "pass"),
        synthetic("interrupt-me", "pause"),
        synthetic("hang", "hang", timeout=1),
        synthetic("later-independent", "pass"),
        {"id": "missing-route", "kind": "gap", "reason": "route source absent", "depends_on": [], "timeout_seconds": 15},
    ]
    directory = seed(root, "lifecycle", base, cases)
    with subprocess.Popen(cli(directory, "resume"), stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True) as process:
        try:
            state = await_state(directory, lambda s: s["cases"]["interrupt-me"]["status"] == "running")
            assert state["cases"]["crash"]["status"] == "failed"
            assert state["cases"]["downstream"]["status"] == "blocked"
            assert state["cases"][long_case_id]["status"] == "passed"
            command(directory, "resume", expected=3)
            assert command(directory, "status")["phase"] == "running"
            command(directory, "cancel")
            stdout, stderr = process.communicate(timeout=15)
            assert process.returncode == 2, (stdout, stderr)
            cancelled = json.loads(stdout)
            assert cancelled["phase"] == "cancelled"
            assert cancelled["cases"]["interrupt-me"]["status"] == "unrun"
        finally:
            if process.poll() is None:
                process.kill()
                process.wait(timeout=10)
    resumed = command(directory, "resume", expected=1)
    assert resumed["phase"] == "finished"
    assert resumed["model_calls"] == 0
    assert resumed["counts"] == {"passed": 3, "failed": 2, "blocked": 2, "inconclusive": 0, "unrun": 0, "running": 0}
    assert resumed["cases"][long_case_id]["attempt_count"] == 1
    assert resumed["cases"]["interrupt-me"]["attempt_count"] == 2
    state = campaign.read_json(directory / "state.json")
    interrupted = state["cases"]["interrupt-me"]["attempts"][0]
    assert interrupted["status"] == "inconclusive" and interrupted["reason"] == "cancelled"
    assert (directory / interrupted["folder"] / "worker.log").is_file()
    assert state["cases"]["hang"]["attempts"][0]["failure_kind"] == "timeout"
    stages = [attempt["stage"] for record in state["cases"].values() for attempt in record["attempts"]]
    assert len(set(stages)) == len(stages)
    independent = state["cases"][long_case_id]["attempts"][0]
    assert long_case_id in Path(independent["folder"]).parts
    assert long_case_id not in Path(independent["stage"]).parts
    assert command(directory, "resume", expected=1)["cases"] == resumed["cases"]

    for number in (1, 2, 3):
        evidence = directory / f"evidence-{number}.txt"
        evidence.write_text(f"synthetic evidence {number}", encoding="ascii")
        args = ("--retry", "crash", "--evidence", evidence, "--hypothesis", f"test {number}")
        attempt = command(directory, "resume", *args, expected=1 if number < 3 else 3)
        if number < 3:
            assert attempt["cases"]["crash"]["attempt_count"] == number + 1
        if number == 1:
            command(directory, "resume", *args, expected=3)
    assert command(directory, "status")["cases"]["crash"]["attempt_count"] == 3
    resumed["attempts"] = {
        case["id"]: [{key: attempt[key] for key in ("number", "status", "reason", "exit_code", "failure_kind")
                      if key in attempt} for attempt in case["attempts"]]
        for case in state["cases"].values()
    }
    return resumed


def interrupted(root, base):
    directory = seed(root, "interrupted", base, [synthetic("ongoing", "pause")])
    with subprocess.Popen(cli(directory, "resume"), stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True) as process:
        try:
            first = await_state(directory, lambda s: s["cases"]["ongoing"]["status"] == "running")
            attempt = first["cases"]["ongoing"]["attempts"][0]
            deadline = time.monotonic() + 5
            while not (directory / attempt["folder"] / "worker.log").is_file() and time.monotonic() < deadline:
                time.sleep(0.05)
            assert (directory / attempt["folder"] / "worker.log").is_file()
        finally:
            process.kill()
            process.communicate(timeout=10)
    resumed = command(directory, "resume")
    assert resumed["cases"]["ongoing"]["attempt_count"] == 2
    history = campaign.read_json(directory / "state.json")["cases"]["ongoing"]["attempts"]
    assert [(attempt["status"], attempt["reason"]) for attempt in history] == [
        ("inconclusive", "previous supervisor was interrupted"), ("passed", "synthetic adapter completed"),
    ]
    return resumed


def budget(root, base):
    directory = seed(root, "budget", base, [synthetic("ongoing", "pause")], wall_seconds=1)
    result = command(directory, "resume", expected=2)
    assert result["phase"] == "budget-exhausted" and result["counts"]["unrun"] == 1
    return result


def owned_tree_cleanup(root):
    marker = root / "descendant-pid.txt"
    helper = root / "tree.py"
    helper.write_text(
        "import subprocess, sys, time\nfrom pathlib import Path\n"
        "child = subprocess.Popen([sys.executable, '-c', 'import time; time.sleep(60)'])\n"
        "Path(sys.argv[1]).write_text(str(child.pid))\n"
        "child.wait()\n",
        encoding="ascii",
    )
    with (root / "tree.log").open("wb") as log:
        worker = campaign.WorkerTree([str(helper), str(marker)], log)
    try:
        worker.start()
        deadline = time.monotonic() + 5
        while not marker.is_file() and time.monotonic() < deadline:
            time.sleep(0.05)
        child_pid = int(marker.read_text())
        if os.name == "nt":
            import ctypes
            from ctypes import wintypes
            kernel = ctypes.WinDLL("kernel32", use_last_error=True)
            kernel.OpenProcess.argtypes = [wintypes.DWORD, wintypes.BOOL, wintypes.DWORD]
            kernel.OpenProcess.restype = wintypes.HANDLE
            kernel.WaitForSingleObject.argtypes = [wintypes.HANDLE, wintypes.DWORD]
            kernel.CloseHandle.argtypes = [wintypes.HANDLE]
            handle = kernel.OpenProcess(0x100000, False, child_pid)
            assert handle, ctypes.WinError(ctypes.get_last_error())
            try:
                worker.close()
                assert kernel.WaitForSingleObject(handle, 5000) == 0
            finally:
                kernel.CloseHandle(handle)
        else:
            worker.close()
        assert worker.process.poll() is not None
    finally:
        if worker.process.poll() is None:
            worker.close()
    return True


def manifest_validation(root, base):
    manifest = root / "validation.json"
    good = {**base, "cases": [{"id": "gap", "kind": "gap", "reason": "blocked"}]}
    campaign.atomic_json(manifest, good)
    assert campaign.bounded_manifest(manifest)["cases"][0]["depends_on"] == []
    for cases in (
        [{**good["cases"][0], "depends_on": ["unknown"]}],
        [{**good["cases"][0], "depends_on": ["gap"]}],
        [good["cases"][0], good["cases"][0]],
    ):
        campaign.atomic_json(manifest, {**good, "cases": cases})
        try:
            campaign.bounded_manifest(manifest)
        except ValueError:
            continue
        raise AssertionError("invalid case graph accepted")
    return True


def matched_fix_registration(root, base):
    inputs = {}
    for field in ("keys", "expectations", "fixture"):
        path = root / f"{field}.json"
        path.write_text(field, encoding="ascii")
        inputs[field] = str(path)
    case = {"id": "regression", "kind": "replay", "profile": "all-mods", **inputs,
            "timeout_seconds": 15, "depends_on": []}
    directory = seed(root, "fix-registration", base, [case])
    state = campaign.read_json(directory / "state.json")
    folder = Path("attempts") / "regression" / "1"
    (directory / folder).mkdir(parents=True)
    after_file = directory / folder / "report.json"
    after = {
        "schema": 1, "exit_code": 0,
        "stock_game_data": state["identity"]["stock_game_data"],
        "executable_sha256": state["manifest"]["build"]["sha256"],
        "profile": case["profile"],
        "fixture_sha256": run.sha256(Path(inputs["fixture"])),
        "key_script_sha256": run.sha256(Path(inputs["keys"])),
        "expectations_sha256": run.sha256(Path(inputs["expectations"])),
        "converted_manifest_sha256": "1" * 64,
    }
    campaign.atomic_json(after_file, after)
    attempt = {"number": 1, "status": "passed", "folder": str(folder), "report_sha256": run.sha256(after_file)}
    state["cases"]["regression"].update(status="passed", attempts=[attempt])
    campaign.atomic_json(directory / "state.json", state)
    baseline = {**after, "exit_code": 1, "executable_sha256": "2" * 64}
    before_file = directory / "before.json"
    args = ("--case", "regression", "--commit", state["identity"]["source_revision"], "--before", before_file)
    for field, wrong in (("profile", "vanilla"), ("key_script_sha256", "3" * 64),
                         ("fixture_sha256", "4" * 64), ("stock_game_data", {}),
                         ("expectations_sha256", "5" * 64), ("executable_sha256", after["executable_sha256"])):
        campaign.atomic_json(before_file, {**baseline, field: wrong})
        command(directory, "record-fix", "--defect", "synthetic-defect", *args, expected=3)
    campaign.atomic_json(before_file, baseline)
    for _ in range(2):
        command(directory, "record-fix", "--defect", "synthetic-defect", *args)
    command(directory, "record-fix", "--defect", "duplicate-defect", *args, expected=3)
    state = campaign.read_json(directory / "state.json")
    assert len(state["fixes"]) == 1
    assert sum(event["action"] == "fix-registered" for event in state["events"]) == 1
    return True


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--report", type=Path)
    args = parser.parse_args()
    with TemporaryDirectory(prefix="relive-campaign-selftest-") as folder:
        root = Path(folder)
        base = stage_synthetic(root)
        results = {
            "synthetic": True,
            "manifest_validation": manifest_validation(root, base),
            "lifecycle": lifecycle(root, base),
            "abrupt_interruption": interrupted(root, base),
            "budget": budget(root, base),
            "owned_process_tree_terminated": owned_tree_cleanup(root),
            "matched_fix_registration": matched_fix_registration(root, base),
        }
        if args.report:
            args.report.parent.mkdir(parents=True, exist_ok=True)
            campaign.atomic_json(args.report, results)
    print("PASS manifest, crash continuation, case timeout, cancel/resume, abrupt resume, retry cap, budget, process-tree cleanup and matched fix registration")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
