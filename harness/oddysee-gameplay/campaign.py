"""Run a finite local Oddysee campaign with retained attempt evidence."""

import argparse
import contextlib
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import signal
import subprocess
import sys
import tempfile
import time
import uuid

import run


MODULE = Path(__file__).resolve().parent
SCRIPT = Path(__file__).resolve()
REPO = MODULE.parents[1]
STATUSES = ("passed", "failed", "blocked", "inconclusive", "unrun")
MAX_ATTEMPTS = 3
HASH = re.compile(r"[0-9a-f]{64}")
CASE_ID = re.compile(r"[a-z0-9][a-z0-9_-]{0,63}")
CASE_FIELDS = {
    "profiles": {"fixture", "expect_camera"},
    "replay": {"profile", "fixture", "keys", "recording", "expectations", "record_only"},
    "gap": {"reason"},
}
PATH_FIELDS = ("fixture", "keys", "recording", "expectations")


def atomic_json(path, value):
    temporary = path.with_name(f".{path.name}-{uuid.uuid4().hex}.tmp")
    try:
        with temporary.open("x", encoding="utf-8") as stream:
            json.dump(value, stream, indent=2, allow_nan=False)
            stream.write("\n")
            stream.flush()
            os.fsync(stream.fileno())
        for retry in range(10):
            try:
                temporary.replace(path)
                break
            except PermissionError:
                if retry == 9:
                    raise
                time.sleep(0.05)
    finally:
        temporary.unlink(missing_ok=True)


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8-sig"))


def integer(value, low, high, label):
    if type(value) is not int or not low <= value <= high:
        raise ValueError(f"{label} must be an integer from {low} to {high}")
    return value


def exact_keys(data, keys, label):
    if not isinstance(data, dict) or data.keys() - keys:
        raise ValueError(f"invalid or unknown {label} fields")


def bounded_manifest(path):
    if path.stat().st_size > 1024 * 1024:
        raise ValueError("manifest exceeds 1 MiB")
    data = read_json(path)
    exact_keys(data, {"schema", "build", "game_data", "converted_from", "workers", "wall_seconds", "cases"}, "manifest")
    if type(data["schema"]) is not int or data["schema"] != 1:
        raise ValueError("unsupported campaign schema")
    build = data["build"]
    exact_keys(build, {"executable", "sha256", "sdl3_sha256"}, "build")
    for field in ("sha256", "sdl3_sha256"):
        if not isinstance(build[field], str) or not HASH.fullmatch(build[field].lower()):
            raise ValueError(f"invalid build {field}")
        build[field] = build[field].lower()

    def resolve(value):
        if not isinstance(value, str) or not value or "\0" in value:
            raise ValueError("invalid campaign path")
        return str((path.parent / value).resolve())

    build["executable"] = resolve(build["executable"])
    data["game_data"] = resolve(data["game_data"])
    data["converted_from"] = resolve(data["converted_from"])
    data["workers"] = integer(data.get("workers", 1), 1, 5, "workers")
    data["wall_seconds"] = integer(data.get("wall_seconds", 900), 1, 86400, "wall_seconds")
    cases = data["cases"]
    if not isinstance(cases, list) or not 1 <= len(cases) <= 100:
        raise ValueError("manifest must contain 1 to 100 cases")
    ids = set()
    for case in cases:
        if not isinstance(case, dict):
            raise ValueError("each case must be an object")
        case_id, kind = case.get("id"), case.get("kind")
        if not isinstance(case_id, str) or not CASE_ID.fullmatch(case_id) or case_id in ids:
            raise ValueError(f"invalid or duplicate case id {case_id!r}")
        if kind not in CASE_FIELDS:
            raise ValueError(f"{case_id}: unknown case kind")
        exact_keys(case, {"id", "kind", "depends_on", "timeout_seconds"} | CASE_FIELDS[kind], "case")
        ids.add(case_id)
        deps = case.setdefault("depends_on", [])
        if not isinstance(deps, list) or any(not isinstance(dep, str) for dep in deps) or len(set(deps)) != len(deps):
            raise ValueError(f"{case_id}: depends_on must list distinct case IDs")
        case["timeout_seconds"] = integer(case.get("timeout_seconds", 180), 1, 3600, f"{case_id} timeout_seconds")
        for key in PATH_FIELDS:
            if key in case:
                case[key] = resolve(case[key])
        if kind == "profiles":
            camera = case["expect_camera"]
            if not isinstance(camera, list) or len(camera) != 3 or any(type(value) is not int for value in camera):
                raise ValueError(f"{case_id}: expect_camera must be [level, path, camera]")
            if "fixture" not in case:
                raise ValueError(f"{case_id}: a named fixture is required")
        elif kind == "gap":
            if not isinstance(case.get("reason"), str) or not case["reason"].strip():
                raise ValueError(f"{case_id}: a gap reason is required")
        else:
            if case.get("profile") not in run.PROFILES or ("keys" in case) == ("recording" in case):
                raise ValueError(f"{case_id}: need a supported profile and exactly one input source")
            if type(case.get("record_only", False)) is not bool or (case.get("record_only") and "keys" not in case):
                raise ValueError(f"{case_id}: record_only requires a key fixture")
            if "expectations" not in case:
                raise ValueError(f"{case_id}: independent expectations are required")
    pending = {case["id"]: set(case["depends_on"]) for case in cases}
    if any(deps - ids for deps in pending.values()):
        raise ValueError("unknown dependency")
    while pending:
        ready = {case_id for case_id, deps in pending.items() if not deps}
        if not ready:
            raise ValueError("dependency cycle")
        pending = {case_id: deps - ready for case_id, deps in pending.items() if case_id not in ready}
    return data


def git(*args):
    return subprocess.check_output(["git", *args], cwd=REPO, stderr=subprocess.PIPE)


def source_identity():
    return {
        "source_revision": git("rev-parse", "HEAD").decode().strip(),
        "engine_diff_sha256": hashlib.sha256(
            git("diff", "--no-ext-diff", "--ignore-submodules=all", "--binary", "HEAD", "--", "Source")
        ).hexdigest(),
    }


def build_identity(data):
    build = data["build"]
    executable = Path(build["executable"])
    files = [executable, *sorted(executable.parent.glob("*.dll"))]
    fingerprints = run.file_manifest(executable.parent, files)
    if fingerprints.get(executable.name.lower()) != build["sha256"] or fingerprints.get("sdl3.dll") != build["sdl3_sha256"]:
        raise ValueError("supplied executable or SDL3.dll differs from the declared build")
    return files, fingerprints


def identity(data):
    _, binaries = build_identity(data)
    stock = run.stock_manifest(Path(data["game_data"]))
    converted = Path(data["converted_from"]) / "relive_data" / "ao"
    if not {"s1.lvl", "r1.lvl"} <= stock.keys() or stock != run.stock_manifest(Path(data["converted_from"])):
        raise ValueError("stock Oddysee files must match the converted stage")
    if not (converted / "data_version.json").is_file():
        raise ValueError("completed Oddysee conversion is required")
    return {
        **source_identity(),
        "binaries": binaries,
        "stock_game_data": stock,
        "converted_files": run.converted_manifest(converted),
        "adapters": {name: run.sha256(MODULE / name) for name in ("campaign.py", "run.py", "replay.py", "config.json")},
        "inputs": {case[key]: run.sha256(Path(case[key])) for case in data["cases"] for key in PATH_FIELDS if key in case},
    }


@contextlib.contextmanager
def writer_lock(directory):
    with (directory / "writer.lock").open("a+b") as stream:
        stream.seek(0)
        try:
            if os.name == "nt":
                import msvcrt
                msvcrt.locking(stream.fileno(), msvcrt.LK_NBLCK, 1)
            else:
                import fcntl
                fcntl.flock(stream, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except OSError as error:
            raise ValueError("campaign already has an active writer") from error
        yield


class WorkerTree:
    """Keep adapter descendants inside an owned Windows job or POSIX group."""

    def __init__(self, command, log):
        options = {"start_new_session": True} if os.name != "nt" else {}
        self.process = subprocess.Popen(
            [sys.executable, "-B", str(SCRIPT), "_worker", *command],
            cwd=REPO, stdin=subprocess.PIPE, stdout=log, stderr=subprocess.STDOUT, **options,
        )
        self.job = None
        if os.name == "nt":
            try:
                self._assign_job()
            except BaseException:
                self.process.kill()
                self.process.wait()
                self.process.stdin.close()
                self.close()
                raise

    def _assign_job(self):
        import ctypes
        from ctypes import wintypes

        class BasicLimits(ctypes.Structure):
            _fields_ = [
                ("process_time", ctypes.c_longlong), ("job_time", ctypes.c_longlong),
                ("flags", wintypes.DWORD), ("min_working_set", ctypes.c_size_t),
                ("max_working_set", ctypes.c_size_t), ("process_limit", wintypes.DWORD),
                ("affinity", ctypes.c_size_t), ("priority", wintypes.DWORD), ("scheduling", wintypes.DWORD),
            ]

        class ExtendedLimits(ctypes.Structure):
            _fields_ = [("basic", BasicLimits), ("io", ctypes.c_ulonglong * 6), ("memory", ctypes.c_size_t * 4)]

        kernel = ctypes.WinDLL("kernel32", use_last_error=True)
        kernel.CreateJobObjectW.argtypes = [wintypes.LPVOID, wintypes.LPCWSTR]
        kernel.CreateJobObjectW.restype = wintypes.HANDLE
        kernel.SetInformationJobObject.argtypes = [wintypes.HANDLE, ctypes.c_int, wintypes.LPVOID, wintypes.DWORD]
        kernel.AssignProcessToJobObject.argtypes = [wintypes.HANDLE, wintypes.HANDLE]
        kernel.CloseHandle.argtypes = [wintypes.HANDLE]
        self.kernel = kernel
        self.job = kernel.CreateJobObjectW(None, None)
        limits = ExtendedLimits()
        limits.basic.flags = 0x2000  # JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE
        if not self.job or not kernel.SetInformationJobObject(self.job, 9, ctypes.byref(limits), ctypes.sizeof(limits)):
            raise ctypes.WinError(ctypes.get_last_error())
        # Popen retains the original kernel handle, so this cannot attach to another process after PID reuse.
        if not kernel.AssignProcessToJobObject(self.job, int(self.process._handle)):
            raise ctypes.WinError(ctypes.get_last_error())

    def start(self):
        try:
            self.process.stdin.write(b"start\n")
            self.process.stdin.flush()
        finally:
            self.process.stdin.close()

    def close(self):
        if self.job:
            self.kernel.CloseHandle(self.job)
            self.job = None
        elif os.name != "nt":
            with contextlib.suppress(ProcessLookupError):
                os.killpg(self.process.pid, signal.SIGKILL)
        if self.process.poll() is None:
            self.process.kill()
        self.process.wait(timeout=10)


def adapter_command(data, case, binary, runtime):
    command = [str(MODULE / ("run.py" if case["kind"] == "profiles" else "replay.py")),
               "--executable", str(binary), "--game-data", data["game_data"],
               "--converted-from", data["converted_from"], "--stage-root", str(runtime)]
    for flag in PATH_FIELDS:
        if flag in case:
            command.extend((f"--{flag}", case[flag]))
    if case["kind"] == "profiles":
        command.extend(("--expect-camera", *map(str, case["expect_camera"])))
    else:
        command.extend(("--profile", case["profile"], "--timeout", str(case["timeout_seconds"])))
        if case.get("record_only"):
            command.append("--record-only")
    return command


def event(state, **fields):
    state["events"].append({"at": time.time(), **fields})


def sandboxed_file(path, root):
    return path.is_file() and path.resolve().is_relative_to(root.resolve())


def report_result(state, case, attempt, exit_code, directory):
    folder = directory / attempt["folder"]
    with (folder / "worker.log").open("rb") as stream:
        stream.seek(max(0, stream.seek(0, os.SEEK_END) - 65536))
        tail = stream.read().decode("utf-8", errors="replace")
    match = re.findall(r"^(?:PASS|FAIL) .+ \((.+report\.json)\)\s*$", tail, re.MULTILINE)
    if case["kind"] == "_selftest":
        if exit_code == 0:
            return "passed", "synthetic adapter completed", {}
        return "failed", f"synthetic crash exit {exit_code}", {}
    if not match:
        status = "failed" if exit_code < 0 or exit_code >= 0x80000000 else "inconclusive"
        return status, f"worker exited {exit_code} without a checked adapter report", {}
    path = Path(match[-1])
    if not sandboxed_file(path, MODULE / "runs"):
        return "inconclusive", "adapter report path is outside the harness runs directory", {}
    report = read_json(path)
    shutil.copyfile(path, folder / "report.json")
    metadata = {"report": str(path), "report_sha256": run.sha256(folder / "report.json")}
    if report.get("exit_code") != exit_code:
        return "inconclusive", "adapter report and worker exit status disagree", metadata
    if exit_code == 3:
        return "inconclusive", report.get("reason", "adapter could not verify case"), metadata
    for key in ("source_revision", "stock_game_data"):
        if report.get(key) != state["identity"][key]:
            return "inconclusive", f"adapter reported unexpected {key}", metadata
    build = state["manifest"]["build"]
    if case["kind"] == "profiles":
        expected = state["identity"]["binaries"]
        if report.get("supplied_build_files") != expected or report.get("seeded_conversion_files") != state["identity"]["converted_files"]:
            return "inconclusive", "adapter used different build or conversion files", metadata
    else:
        expected_conversion = hashlib.sha256(
            json.dumps(state["identity"]["converted_files"], sort_keys=True).encode()
        ).hexdigest()
        if (report.get("profile") != case["profile"] or report.get("executable_sha256") != build["sha256"]
                or report.get("sdl3_sha256") != build["sdl3_sha256"]
                or report.get("converted_manifest_sha256") != expected_conversion):
            return "inconclusive", "adapter used a different profile, build or conversion", metadata
        for key, field in (("keys", "key_script_sha256"), ("expectations", "expectations_sha256")):
            if key in case and report.get(field) != state["identity"]["inputs"][case[key]]:
                return "inconclusive", f"adapter used a different {key} file", metadata
        if "recording" in case and report.get("recording_sha256") != state["identity"]["inputs"][case["recording"]]:
            return "inconclusive", "adapter used a different native recording", metadata
        metadata["replay_steps"] = sum((entry.get("complete_step") or 0) for entry in report["runs"]
                                       if entry["exit_code"] == 0 and entry["name"] != "capture")
        if any(entry.get("timed_out") for entry in report["runs"]):
            metadata["failure_kind"] = "timeout"
        elif any(entry["exit_code"] < 0 or entry["exit_code"] >= 0x80000000 for entry in report["runs"]):
            metadata["failure_kind"] = "crash"
    if "fixture" in case and report.get("fixture_sha256") != state["identity"]["inputs"][case["fixture"]]:
        return "inconclusive", "adapter used a different named fixture", metadata
    if case["kind"] == "profiles" and "exited early with status" in report.get("reason", ""):
        metadata["failure_kind"] = "crash"
    if exit_code in (0, 1):
        return ("passed" if exit_code == 0 else "failed"), report["reason"], metadata
    return "inconclusive", report.get("reason", "adapter returned an unknown result"), metadata


def finish_attempt(state, record, attempt, status, reason, **metadata):
    attempt.update(status=status, reason=reason, ended_at=time.time(), **metadata)
    record.update(status=status, reason=reason)
    if status == "failed":
        signature = hashlib.sha256(reason.encode("utf-8")).hexdigest()
        attempt["failure_signature"] = signature
        affected = state["failure_groups"].setdefault(signature, [])
        if record["id"] not in affected:
            affected.append(record["id"])
    event(state, action="attempt-finished", case=record["id"], attempt=attempt["number"], status=status, reason=reason)


def stop_attempt(state, record, attempt, reason):
    finish_attempt(state, record, attempt, "inconclusive", reason)
    if len(record["attempts"]) < MAX_ATTEMPTS:
        record["status"] = "unrun"


def launch(directory, state, case, record):
    number = len(record["attempts"]) + 1
    relative = Path("attempts") / case["id"] / str(number)
    folder = directory / relative
    stage_root = Path(state["stage_root"])
    stage_root.mkdir(parents=True, exist_ok=True)
    # The engine also has to open converted assets below this path on Windows.
    work = Path(tempfile.mkdtemp(prefix="a-", dir=stage_root))
    attempt = {"number": number, "status": "running", "folder": str(relative), "stage": str(work),
               "began_at": time.time()}
    record["attempts"].append(attempt)
    record["status"] = "running"
    event(state, action="attempt-starting", case=case["id"], attempt=number)
    atomic_json(directory / "state.json", state)
    folder.mkdir(parents=True, exist_ok=False)
    if case["kind"] == "_selftest":
        command = ["_synthetic", case["test"]]
    else:
        manifest = state["manifest"]
        if source_identity() != {key: state["identity"][key] for key in source_identity_keys()}:
            raise ValueError("engine revision or tracked source changed during campaign")
        for key in PATH_FIELDS:
            if key in case and run.sha256(Path(case[key])) != state["identity"]["inputs"][case[key]]:
                raise ValueError(f"case {key} changed during campaign")
        files, fingerprints = build_identity(manifest)
        if fingerprints != state["identity"]["binaries"]:
            raise ValueError("build dependencies changed during campaign")
        binaries = work / "build"
        binaries.mkdir()
        for path in files:
            shutil.copyfile(path, binaries / path.name)
        if run.file_manifest(binaries, list(binaries.iterdir())) != fingerprints:
            raise ValueError("worker build copy differs from campaign build")
        command = adapter_command(manifest, case, binaries / files[0].name, work / "runtime")
    atomic_json(folder / "launch.json", {"argv": [sys.executable, "-B", *command], "stage": str(work)})
    with (folder / "worker.log").open("wb") as log:
        worker = WorkerTree(command, log)
    try:
        worker.start()
    except BaseException:
        worker.close()
        raise
    return worker, attempt, time.monotonic()


def source_identity_keys():
    return ("source_revision", "engine_diff_sha256")


def latest_outcome(state, case):
    return state["cases"][case]["status"]


def schedule(directory, state):
    manifest = state["manifest"]
    cases = manifest["cases"]
    active = {}
    started = time.monotonic()
    state["phase"] = "running"
    state["invocation"] = uuid.uuid4().hex
    event(state, action="run-started", invocation=state["invocation"])
    atomic_json(directory / "state.json", state)
    cancellation = directory / f"cancel-{state['invocation']}.json"
    stop_reason = None
    try:
        while True:
            for case_id, (case, worker, attempt, launch_at) in list(active.items()):
                result = worker.process.poll()
                if result is None and time.monotonic() - launch_at < case["timeout_seconds"]:
                    continue
                worker.close()
                del active[case_id]
                record = state["cases"][case_id]
                if result is None:
                    finish_attempt(state, record, attempt, "failed", "case wall-clock timeout", failure_kind="timeout")
                else:
                    try:
                        status, reason, metadata = report_result(state, case, attempt, result, directory)
                        if case["kind"] != "_selftest" and source_identity() != {
                            key: state["identity"][key] for key in source_identity_keys()
                        }:
                            status, reason = "inconclusive", "engine sources changed during attempt"
                    except (OSError, ValueError, TypeError, KeyError, subprocess.SubprocessError) as error:
                        status, reason, metadata = "inconclusive", f"could not validate adapter evidence: {error}", {}
                    finish_attempt(state, record, attempt, status, reason, exit_code=result, **metadata)
                atomic_json(directory / "state.json", state)
            if cancellation.exists():
                stop_reason = "cancelled"
                break
            if time.monotonic() - started >= manifest["wall_seconds"]:
                stop_reason = "budget-exhausted"
                break
            changed = False
            for case in cases:
                record = state["cases"][case["id"]]
                if record["status"] != "unrun":
                    continue
                prerequisites = [latest_outcome(state, dep) for dep in case["depends_on"]]
                if any(status in ("failed", "blocked", "inconclusive") for status in prerequisites):
                    record.update(status="blocked", reason="a dependency did not pass")
                elif any(status != "passed" for status in prerequisites):
                    continue
                elif case["kind"] == "gap":
                    record.update(status="blocked", reason=case["reason"])
                elif len(active) < manifest["workers"]:
                    try:
                        worker, attempt, launch_at = launch(directory, state, case, record)
                        active[case["id"]] = (case, worker, attempt, launch_at)
                    except (OSError, ValueError, subprocess.SubprocessError) as error:
                        reason = f"could not launch isolated worker: {error}"
                        if record["status"] == "running":
                            finish_attempt(state, record, record["attempts"][-1], "inconclusive", reason)
                        else:
                            record.update(status="inconclusive", reason=reason)
                else:
                    continue
                if record["status"] == "blocked":
                    event(state, action="case-blocked", case=case["id"], reason=record["reason"])
                changed = True
                atomic_json(directory / "state.json", state)
            if not changed and not active:
                break
            if active:
                time.sleep(0.1)
    except KeyboardInterrupt:
        stop_reason = "interrupted"
    except BaseException:
        stop_reason = "supervisor-error"
        raise
    finally:
        for case_id, (_, worker, attempt, _) in active.items():
            worker.close()
            stop_attempt(state, state["cases"][case_id], attempt, stop_reason or "interrupted")
        for record in state["cases"].values():
            if record["status"] == "running":
                stop_attempt(state, record, record["attempts"][-1], stop_reason or "interrupted")
        state["phase"] = stop_reason or "finished"
        state["wall_elapsed_seconds"] += round(time.monotonic() - started, 3)
        event(state, action="run-stopped", phase=state["phase"])
        atomic_json(directory / "state.json", state)
    return summarize(state)


def summarize(state):
    records = list(state["cases"].values())
    counts = {status: sum(record["status"] == status for record in records) for status in (*STATUSES, "running")}
    steps = sum(attempt.get("replay_steps", 0) for record in records for attempt in record["attempts"]
                if attempt["status"] == "passed")
    elapsed = state["wall_elapsed_seconds"]
    return {
        "phase": state["phase"], "counts": counts, "wall_elapsed_seconds": elapsed,
        "successful_playback_steps": steps,
        "playback_steps_per_campaign_second": round(steps / elapsed, 3) if elapsed else 0,
        "model_calls": 0, "source_revision": state["identity"].get("source_revision"),
        "build": state["manifest"].get("build"), "fixes": state["fixes"],
        "cases": {record["id"]: {"status": record["status"], "reason": record.get("reason"),
                                  "attempt_count": len(record["attempts"])} for record in records},
    }


def new_state(manifest, fingerprints, stage_root):
    return {
        "schema": 1, "phase": "ready", "manifest": manifest, "identity": fingerprints,
        "stage_root": str(stage_root), "wall_elapsed_seconds": 0, "events": [],
        "failure_groups": {}, "fixes": {}, "retry_evidence": {},
        "cases": {case["id"]: {"id": case["id"], "status": "unrun", "attempts": []}
                  for case in manifest["cases"]},
    }


def recover(state):
    for record in state["cases"].values():
        if record["status"] == "running":
            stop_attempt(state, record, record["attempts"][-1], "previous supervisor was interrupted")


def retry(state, args):
    if not args.retry:
        if args.evidence or args.hypothesis:
            raise ValueError("retry evidence and hypothesis require --retry")
        return
    if not args.evidence or not args.hypothesis or not args.hypothesis.strip():
        raise ValueError("--retry requires new --evidence and a --hypothesis")
    record = state["cases"].get(args.retry)
    if not record or record["status"] not in ("failed", "inconclusive") or len(record["attempts"]) >= MAX_ATTEMPTS:
        raise ValueError("retry needs a failed or inconclusive case with attempts remaining")
    digest = run.sha256(args.evidence.resolve(strict=True))
    prior = state["retry_evidence"].setdefault(args.retry, {})
    if digest in prior:
        raise ValueError("retry evidence was already used")
    prior[digest] = {"path": str(args.evidence.resolve()), "hypothesis": args.hypothesis}
    record.update(status="unrun", reason="explicit retry with new evidence")
    pending = {args.retry}
    while pending:
        dependency = pending.pop()
        for case in state["manifest"]["cases"]:
            dependent = state["cases"][case["id"]]
            if dependency in case["depends_on"] and dependent.get("reason") == "a dependency did not pass":
                dependent.update(status="unrun", reason="dependency queued for retry")
                pending.add(case["id"])
    event(state, action="retry-authorized", case=args.retry, evidence_sha256=digest, hypothesis=args.hypothesis)


def record_fix(state, args, directory):
    record = state["cases"].get(args.case)
    if not record or record["status"] != "passed" or not CASE_ID.fullmatch(args.defect):
        raise ValueError("fix requires a passed campaign case and stable defect ID")
    if not re.fullmatch(r"[0-9a-fA-F]{40}", args.commit):
        raise ValueError("fix commit must be a full Git SHA")
    commit = git("rev-parse", "--verify", args.commit + "^{commit}").decode().strip()
    if subprocess.run(["git", "merge-base", "--is-ancestor", commit, state["identity"]["source_revision"]],
                      cwd=REPO).returncode:
        raise ValueError("fix commit is not in the tested revision")
    before_path = args.before.resolve(strict=True)
    before = read_json(before_path)
    if type(before.get("exit_code")) is not int or before["exit_code"] != 1:
        raise ValueError("before report must retain a failed adapter run")
    attempt = record["attempts"][-1]
    if not attempt.get("report_sha256"):
        raise ValueError("passed case has no scored report")
    report_file = directory / attempt["folder"] / "report.json"
    if run.sha256(report_file) != attempt["report_sha256"]:
        raise ValueError("verified after report changed")
    after = read_json(report_file)
    case = next(case for case in state["manifest"]["cases"] if case["id"] == args.case)
    common = ("stock_game_data", "fixture_sha256")
    if case["kind"] == "profiles":
        match = (*common, "expected_camera", "seeded_conversion_files")
        candidate_artifacts = state["identity"]["binaries"]
        baseline_artifacts = before.get("supplied_build_files", {})
        executable = Path(state["manifest"]["build"]["executable"]).name.lower()
        baseline_executable = baseline_artifacts.get(executable)
        candidate_executable = candidate_artifacts[executable]
    else:
        source_field = "key_script_sha256" if "keys" in case else "recording_sha256"
        match = (*common, "profile", "converted_manifest_sha256", "expectations_sha256", source_field)
        baseline_executable = before.get("executable_sha256")
        candidate_executable = after.get("executable_sha256")
    if before.get("schema") != 1 or after.get("schema") != 1 or after.get("exit_code") != 0:
        raise ValueError("fix registration requires comparable adapter reports")
    if not isinstance(baseline_executable, str) or not HASH.fullmatch(baseline_executable):
        raise ValueError("before report has no verified executable hash")
    if baseline_executable == candidate_executable:
        raise ValueError("before and after reports must identify different executables")
    for field in match:
        if field not in before or field not in after or before[field] != after[field]:
            raise ValueError(f"before and after reports disagree on {field}")
    evidence = {"commit": commit, "case": args.case, "before": str(before_path),
                "before_sha256": run.sha256(before_path), "after_sha256": attempt["report_sha256"],
                "before_executable_sha256": baseline_executable, "after_executable_sha256": candidate_executable}
    existing = state["fixes"].get(args.defect)
    if existing == evidence:
        return
    if existing or any(fix["commit"] == commit for fix in state["fixes"].values()):
        raise ValueError("a different fix registration already uses that defect or commit")
    state["fixes"][args.defect] = evidence
    event(state, action="fix-registered", defect=args.defect, commit=commit, case=args.case)
    atomic_json(directory / "state.json", state)


def worker(args):
    if sys.stdin.buffer.readline() != b"start\n":
        return 3
    if args[0] == "_synthetic":
        if args[1] == "crash":
            os._exit(17)
        if args[1] == "hang":
            time.sleep(60)
        if args[1] == "pause":
            time.sleep(3)
        print(f"synthetic {args[1]} finished")
        return 0
    return subprocess.call([sys.executable, "-B", *args], stdin=subprocess.DEVNULL)


def main(argv=None):
    argv = list(sys.argv[1:] if argv is None else argv)
    if argv[:1] == ["_worker"]:
        return worker(argv[1:])
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    for name in ("start", "status", "cancel", "resume", "record-fix"):
        command = commands.add_parser(name)
        command.add_argument("--run-dir", required=True, type=Path)
        if name == "start":
            command.add_argument("--manifest", required=True, type=Path)
            command.add_argument("--stage-root", type=Path, default=Path(tempfile.gettempdir()) / "relive-campaigns")
        elif name == "resume":
            command.add_argument("--retry", metavar="CASE")
            command.add_argument("--evidence", type=Path)
            command.add_argument("--hypothesis")
        elif name == "record-fix":
            command.add_argument("--case", required=True)
            command.add_argument("--defect", required=True)
            command.add_argument("--commit", required=True)
            command.add_argument("--before", required=True, type=Path)
    args = parser.parse_args(argv)
    directory = args.run_dir.resolve()
    path = directory / "state.json"
    try:
        if args.command == "status":
            print(json.dumps(summarize(read_json(path)), indent=2))
            return 0
        if args.command == "cancel":
            state = read_json(path)
            if state["phase"] != "running":
                raise ValueError("campaign is not running")
            atomic_json(directory / f"cancel-{state['invocation']}.json", {"requested_at": time.time()})
            return 0
        if args.command == "start":
            manifest = bounded_manifest(args.manifest.resolve())
            fingerprints = identity(manifest)
            directory.mkdir(parents=True, exist_ok=False)
            stage_root = args.stage_root.resolve()
            stage_root.mkdir(parents=True, exist_ok=True)
            stage = Path(tempfile.mkdtemp(prefix="r-", dir=stage_root))
        with writer_lock(directory):
            if args.command == "start":
                state = new_state(manifest, fingerprints, stage)
            else:
                state = read_json(path)
                if args.command == "record-fix":
                    record_fix(state, args, directory)
                    return 0
                if identity(state["manifest"]) != state["identity"]:
                    raise ValueError("campaign inputs or source changed. Start a campaign for the new build")
                recover(state)
                retry(state, args)
            result = schedule(directory, state)
        print(json.dumps(result, indent=2))
        if result["phase"] != "finished":
            return 2
        return 0 if result["counts"]["passed"] == len(state["cases"]) else 1
    except (OSError, ValueError, KeyError, TypeError, subprocess.SubprocessError) as error:
        print(f"Campaign error: {error}", file=sys.stderr)
        return 3


if __name__ == "__main__":
    raise SystemExit(main())
