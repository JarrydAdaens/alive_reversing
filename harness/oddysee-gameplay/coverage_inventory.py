"""List authored Oddysee cameras, object types and effective mod keys."""

import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path

import run


# Runtime IDs from MapWrapper.hpp and conversion directory names from data_conversion.hpp.
AO_LEVEL_NAMES = {
    2000: "menu",
    2015: "credits",
    2016: "rupture_farms",
    2017: "monsaic_lines",
    2018: "paramonia",
    2019: "paramonia_temple",
    2020: "stock_yards",
    2021: "stock_yards_return",
    2022: "scrabania",
    2023: "scrabania_temple",
    2024: "board_room",
    2025: "rupture_farms_return",
    2026: "paramonia_temple_escape",
    2027: "scrabania_temple_escape",
}


def replay_visits(reports, conversion_digest):
    visits = {}
    for path in reports:
        report = json.loads(path.read_bytes())
        profile = report["profile"]
        if report["exit_code"] != 0 or profile not in run.PROFILES:
            raise ValueError(f"{path} is not a passed Oddysee replay report")
        if report["converted_manifest_sha256"] != conversion_digest:
            raise ValueError(f"{path} used different converted game data")
        evidence = {
            "report_sha256": run.sha256(path),
            "build_sha256": report["executable_sha256"],
            "start": "named_fixture" if report["fixture_sha256"] else "fresh",
        }
        observed = {
            (AO_LEVEL_NAMES[sample["level"]], sample["path"], sample["camera"])
            for result in report["runs"] if result.get("complete_step")
            for sample in result["state"] if sample["level"] in AO_LEVEL_NAMES
        }
        for location in observed:
            visits.setdefault(location, {}).setdefault(profile, []).append(evidence)
    return visits


def inventory(converted_stage, event_logs, replay_reports):
    conversion = converted_stage / "relive_data" / "ao"
    levels = conversion / "levels"
    paths = sorted(levels.glob("*/*/path.json"))
    if not paths:
        raise ValueError("no converted Oddysee path files found")

    profile_keys = {}
    for log in event_logs:
        events = run.read_events(log)
        startup = next((event for event in events if event["event"] == "startup"), None)
        if not startup or startup["profile"] not in run.PROFILES:
            raise ValueError(f"{log} has no valid Oddysee profile startup")
        profile = startup["profile"]
        run.verify_event_profiles(events, profile)
        keys = sorted(startup["mods"])
        if profile in profile_keys and profile_keys[profile] != keys:
            raise ValueError(f"{profile} startup logs disagree on registered mods")
        profile_keys[profile] = keys
    if len(profile_keys) == len(run.PROFILES) and len({tuple(keys) for keys in profile_keys.values()}) != 1:
        raise ValueError("the profiles disagree on registered mods")

    conversion_digest = None
    if replay_reports:
        manifest = run.converted_manifest(conversion)
        conversion_digest = hashlib.sha256(json.dumps(manifest, sort_keys=True).encode()).hexdigest()
    visits = replay_visits(replay_reports, conversion_digest)
    cameras = []
    total_objects = Counter()
    for path in paths:
        level_name, path_name, _ = path.relative_to(levels).parts
        data = json.loads(path.read_bytes())
        if data["game"] != "AO" or data["map"]["path_id"] != int(path_name):
            raise ValueError(f"invalid Oddysee path identity in {path}")
        for camera in data["map"]["cameras"]:
            number = int(camera["name"]) if camera["name"] else None
            evidence = visits.pop((level_name, int(path_name), number), {})
            object_types = Counter(obj["tlv_type"] for obj in camera.get("map_objects", []))
            total_objects.update(object_types)
            cameras.append({
                "level": level_name,
                "path": int(path_name),
                "camera": number,
                "authored_id": camera["id"],
                "grid": [camera["x"], camera["y"]],
                "objects": dict(sorted(object_types.items())),
                "reachability": "unknown",
                "visits": {profile: evidence.get(profile, []) for profile in run.PROFILES},
            })

    if visits:
        raise ValueError(f"replay reported cameras absent from the conversion: {sorted(visits)}")
    mods = run.REQUIRED_MODS.union(*(set(keys) for keys in profile_keys.values()))
    return {
        "schema": 1,
        "source_path_hashes": run.file_manifest(levels, paths),
        "converted_manifest_sha256": conversion_digest,
        "camera_count": len(cameras),
        "numbered_camera_count": sum(camera["camera"] is not None for camera in cameras),
        "authored_object_count": total_objects.total(),
        "cameras": cameras,
        "authored_types": {name: {"count": count, "interaction": "unrun"}
                           for name, count in sorted(total_objects.items())},
        "profile_readback": profile_keys,
        "mod_behavior": {name: {profile: "unrun" for profile in run.PROFILES} for name in sorted(mods)},
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--converted-from", type=Path, required=True)
    parser.add_argument("--profile-event-log", type=Path, action="append", default=[])
    parser.add_argument("--replay-report", type=Path, action="append", default=[])
    args = parser.parse_args()
    try:
        result = inventory(args.converted_from, args.profile_event_log, args.replay_report)
    except (OSError, ValueError, KeyError, TypeError, run.CheckFailed) as error:
        parser.exit(1, f"FAIL {error}\n")
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
