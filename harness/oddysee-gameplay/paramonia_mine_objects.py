"""Check blast creation, Slig damage and cleanup in the scored armed-mine recording."""

import argparse
import json
from pathlib import Path
import struct

from ao_object_trace import camera_frames, read_fixture_recording

def verify(replay_report):
    report, data = read_fixture_recording(replay_report)
    if report["profile"] != "all-mods":
        raise ValueError("the armed-mine fixture requires all-mods")

    samples = {}
    previous = None
    epoch = 0
    for frame, objects in camera_frames(data, (2018, 1, 3)):
        if previous is not None and frame < previous:
            epoch += 1
        previous = frame
        if epoch != 1:
            continue
        mines = sum(obj.type_id == 8 and obj.position == (2492, 798) for obj in objects)
        blasts = sum(obj.type_id == 30 for obj in objects)
        sligs = [obj.health for obj in objects if obj.type_id == 88 and obj.position == (2513, 798)]
        if frame in (156, 157, 158, 201):
            samples[frame] = {"mine": mines, "ground_explosion": blasts, "slig_health": sligs}

    expected = {
        156: {"mine": 1, "ground_explosion": 0, "slig_health": [65536]},
        157: {"mine": 0, "ground_explosion": 1, "slig_health": [65536]},
        158: {"mine": 0, "ground_explosion": 1, "slig_health": [0]},
        201: {"mine": 0, "ground_explosion": 0, "slig_health": []},
    }
    if samples != expected:
        raise ValueError(f"unexpected mine, blast or Slig samples after F6: {samples}")
    return {"profile": report["profile"], "build": report["executable_sha256"],
            "recording_sha256": report["recording_sha256"], "objects_after_frame_increment": samples}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("replay_report", type=Path)
    args = parser.parse_args()
    try:
        observed = verify(args.replay_report)
    except (KeyError, OSError, TypeError, ValueError, struct.error) as error:
        parser.exit(1, f"FAIL {error}\n")
    print(json.dumps(observed, indent=2))


if __name__ == "__main__":
    main()
