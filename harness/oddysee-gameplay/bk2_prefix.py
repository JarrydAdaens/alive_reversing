"""Adapt a short PlayStation Cross-only menu prefix to a native keyboard fixture."""

import argparse
from decimal import Decimal
import hashlib
from io import BytesIO
import json
from pathlib import Path
import zipfile


SOURCE_FPS = {
    "Octoshock": Decimal("59.94006013870239"),
    "Nymashock": Decimal("59.82627149853177"),
}
NATIVE_FPS = 30
SDL_RETURN = 40
MAX_MOVIE_BYTES = 16 * 1024 * 1024


def read_entry(container, name):
    if container.getinfo(name).file_size > MAX_MOVIE_BYTES:
        raise ValueError(f"oversized archive member {name}")
    return container.read(name)


def read_prefix(archive, length):
    if archive.stat().st_size > MAX_MOVIE_BYTES:
        raise ValueError("oversized archive")
    outer = archive.read_bytes()
    with zipfile.ZipFile(BytesIO(outer)) as container:
        names = container.namelist()
        if "Header.txt" in names:
            source = outer
        elif len(names) == 1 and names[0].lower().endswith(".bk2"):
            source = read_entry(container, names[0])
        else:
            raise ValueError("expected a BK2 or a wrapper containing a single BK2")

    with zipfile.ZipFile(BytesIO(source)) as movie:
        meta = dict(line.split(" ", 1) for line in read_entry(movie, "Header.txt").decode("utf-8-sig").splitlines()
                    if " " in line)
        log = read_entry(movie, "Input Log.txt").decode("utf-8-sig").splitlines()
        start_members = {"Core", "Savestate", "Framebuffer", "SaveRAM"}
        if any(Path(name).stem in start_members for name in movie.namelist()):
            raise ValueError("the source has startup state data")
    if meta.get("Platform") != "PSX" or meta.get("Core") not in SOURCE_FPS:
        raise ValueError("expected a supported PlayStation core")
    if meta.get("GameName") != "Oddworld - Abe's Oddysee (USA) (v1.0)":
        raise ValueError("unexpected source game or revision")
    if any(meta.get(flag, "false").casefold() not in {"false", "0"}
           for flag in ("StartsFromSavestate", "StartsFromSaveRam")):
        raise ValueError("expected a power-on source movie")

    declaration = next((line.partition(":")[2] for line in log if line.startswith("LogKey:")), "")
    columns = [group.rstrip("|").split("|") for group in declaration.split("#") if group]
    if len(columns) != 2 or columns[0][0] not in {"Disc Select", "Disk Index"}:
        raise ValueError("expected one system group and one player group")
    cross = next((name for name in ("P1 Cross", "P1 X") if name in columns[1]), None)
    if cross is None:
        raise ValueError("the player group has no Cross button")
    cross_index = columns[1].index(cross)
    frames = [line for line in log if line.startswith("|")]
    if length > len(frames):
        raise ValueError("the source ends before the proposed cut")
    buttons = []
    disc = None
    for index, row in enumerate(frames[:length]):
        fields = row.split("|")
        if len(fields) != 4 or fields[0] or fields[-1]:
            raise ValueError(f"unexpected input layout at source frame {index}")
        disc_value, separator, controls = fields[1].partition(",")
        if not separator or not disc_value.strip().isdigit() or controls != "." * (len(columns[0]) - 1):
            raise ValueError(f"unsupported system input at source frame {index}")
        if disc is not None and disc != disc_value:
            raise ValueError(f"unsupported disc change at source frame {index}")
        disc = disc_value
        player = fields[2]
        if len(player) != len(columns[1]) or any(char != "." for offset, char in enumerate(player) if offset != cross_index):
            raise ValueError(f"unsupported player input at source frame {index}")
        buttons.append(player[cross_index] != ".")
    return buttons, {
        "archive_sha256": hashlib.sha256(outer).hexdigest(),
        "movie_sha256": hashlib.sha256(source).hexdigest(),
        "author": meta.get("Author", "").strip(),
        "game": meta["GameName"],
        "core": meta["Core"],
        "emulator_version": meta.get("emuVersion"),
        "source_fps": str(SOURCE_FPS[meta["Core"]]),
        "source_frames_total": len(frames),
        "source_frames_used": length,
        "cross_column": cross,
    }


def adapt(buttons, provenance):
    rate = Decimal(provenance["source_fps"])

    def native_step(index):
        return int(Decimal(index * NATIVE_FPS) / rate) + 1

    keys = []
    transitions = []
    previous = False
    for index, pressed in enumerate(buttons):
        if pressed != previous:
            step = native_step(index)
            if transitions and transitions[-1]["native_step"] == step:
                raise ValueError(f"native sampling merges Cross transitions at source frame {index}")
            keys.append([step, SDL_RETURN, pressed, 0])
            transitions.append({"source_frame": index, "native_step": step, "pressed": pressed})
            previous = pressed
    if not transitions:
        raise ValueError("this prefix contains no Cross transition")
    end_step = native_step(len(buttons)) + 4
    if previous:
        keys.append([end_step - 2, SDL_RETURN, False, 0])
    first = transitions[0]["native_step"]
    captures = sorted({max(1, first - 60), max(1, first - 4), min(end_step - 1, first + 30), end_step - 1})
    provenance.update(
        native_fps=NATIVE_FPS, transitions=transitions, synthetic_end_release=previous,
        mapping="Cross to keyboard Return for the title-menu probe only",
    )
    return {"end_step": end_step, "keys": keys, "captures": captures}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("archive", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--frames", type=int, default=1300)
    args = parser.parse_args()
    if not 1 <= args.frames <= 2000:
        parser.error("--frames must be between 1 and 2000")
    try:
        buttons, provenance = read_prefix(args.archive, args.frames)
        output = adapt(buttons, provenance)
        with args.output.open("x", encoding="utf-8") as stream:
            json.dump(output, stream, indent=2)
            stream.write("\n")
    except (OSError, ValueError, KeyError, zipfile.BadZipFile) as error:
        parser.exit(1, f"{error}\n")
    print(json.dumps(provenance, indent=2))


if __name__ == "__main__":
    main()
