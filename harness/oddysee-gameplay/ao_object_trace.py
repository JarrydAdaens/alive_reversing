"""Read object samples immediately after AO replay frame increments."""

import hashlib
import json
from pathlib import Path
import re
import struct
from typing import NamedTuple


FRAME_END = struct.pack("<II", 0xF00DF00D, 12)
NEXT_PUMP = struct.pack("<II", 0xF00DF00D, 3)
REPLAY_STATE = struct.pack("<I", 0x99445101)
REPLAY_END = struct.pack("<I", 0x99445102)


class ObjectSample(NamedTuple):
    type_id: int
    position: tuple[int, int] | None
    motion: int | None
    health: int | None


def read_objects(data, offset):
    count, = struct.unpack_from("<I", data, offset)
    offset += 4
    if count > (len(data) - offset) // 6:
        raise ValueError("invalid object count in recorded frame")
    for _ in range(count):
        type_id, alive = struct.unpack_from("<hI", data, offset)
        offset += 6
        if alive not in (0, 1):
            raise ValueError("invalid live-object flag in recorded frame")
        if alive:
            x, y, _, motion, _, _, health = struct.unpack_from("<iiihhhi", data, offset)
            offset += 22
            yield ObjectSample(type_id, (x >> 16, y >> 16), motion, health)
        else:
            yield ObjectSample(type_id, None, None, None)
    if data[offset:offset + 8] != NEXT_PUMP and data[offset:] != REPLAY_END:
        raise ValueError("object list did not end at a replay boundary")


def read_fixture_recording(path):
    report = json.loads(path.read_bytes())
    profile = report["profile"]
    if report["exit_code"] != 0 or profile not in ("vanilla", "all-mods") or not report["fixture_sha256"]:
        raise ValueError("expected a passed Oddysee fixture replay report")
    data = Path(report["recording"]).read_bytes()
    if hashlib.sha256(data).hexdigest() != report["recording_sha256"]:
        raise ValueError("the native recording differs from its replay report")
    flags = 2 | int(profile == "all-mods")
    if data[:8] != struct.pack("<II", 0x199B, flags) or not data.endswith(REPLAY_END):
        raise ValueError("expected a complete strict AO fixture recording in the reported profile")
    return report, data


def camera_frames(data, location):
    state_tags = iter(re.finditer(re.escape(REPLAY_STATE), data))
    next_state = next(state_tags, None)
    state = None
    for frame_end in re.finditer(re.escape(FRAME_END), data):
        while next_state is not None and next_state.start() < frame_end.start():
            state = struct.unpack_from("<Iiii", data, next_state.end())
            next_state = next(state_tags, None)
        if state and state[1:] == location:
            yield state[0] + 1, list(read_objects(data, frame_end.end()))
