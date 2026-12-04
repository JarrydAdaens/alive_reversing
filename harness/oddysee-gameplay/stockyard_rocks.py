"""Prepare and score the staged Stockyard Escape rock-sack interaction."""

import argparse
import json
from pathlib import Path
import struct

from ao_object_trace import camera_frames, read_fixture_recording


def make_fixture(template, output):
    save = json.loads(template.read_bytes())
    save.update(
        abe_continue_point_camera=3,
        abe_continue_point_path=3,
        abe_continue_point_level="stock_yards",
        abe_continue_point_top_left={"x": 3445, "y": 786},
        abe_continue_point_bottom_right={"x": 3457, "y": 812},
        abe_current_frame=0,
        abe_current_motion="idle",
        abe_flip_x=0,
        abe_health={"fp_value": 65536},
        abe_xpos=3451,
        abe_ypos=788,
        current_camera=3,
        current_level="stock_yards",
        current_path=3,
        controlling_elum=0,
        elum_exists=0,
        abe_throwable_count=0,
    )
    save.pop("mod_timeline", None)
    save.pop("world", None)
    with output.open("x", encoding="utf-8") as stream:
        json.dump(save, stream)


def verify(report_path):
    report, data = read_fixture_recording(report_path)
    expected = {
        2: (0, []),
        3: (0, [(3475, 750)]),
        50: (0, [(3511, 799)]),
        77: (149, [(3511, 799)]),
        83: (149, []),
        138: (145, [(3487, 758)]),
        161: (146, [(3529, 778)]),
        171: (19, [(3624, 796)]),
        183: (19, []),
        211: (23, []),
    }
    actual = {}
    for frame, objects in camera_frames(data, (2020, 3, 3)):
        if frame not in expected:
            continue
        if frame in actual:
            raise ValueError(f"Stockyard scenario rewound through frame {frame}")
        abe = next(obj for obj in objects if obj.type_id == 43)
        rocks = [obj.position for obj in objects if obj.type_id == 70]
        actual[frame] = (abe.motion, rocks)
    if actual != expected:
        raise ValueError(f"unexpected rock and Abe motion samples: {actual}")
    return {"profile": report["profile"], "build": report["executable_sha256"],
            "recording_sha256": report["recording_sha256"], "frames": actual}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    fixture = commands.add_parser("fixture")
    fixture.add_argument("template", type=Path)
    fixture.add_argument("output", type=Path)
    observe = commands.add_parser("verify")
    observe.add_argument("report", type=Path)
    args = parser.parse_args()
    try:
        if args.command == "fixture":
            make_fixture(args.template, args.output)
        else:
            print(json.dumps(verify(args.report), indent=2))
    except (KeyError, OSError, StopIteration, TypeError, ValueError, struct.error) as error:
        parser.exit(1, f"FAIL {error}\n")


if __name__ == "__main__":
    main()
