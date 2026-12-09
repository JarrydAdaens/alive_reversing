---
name: backlog-1
description: Unscheduled work inventory for the fork.
metadata:
  version: "3.0"
  agentic_rails_source_version: "3.0"
  owner: "Jarryd Adaens"
  repo: "alive_reversing"
---
<!-- Adapted from the Agentic Rails context starter for R.E.L.I.V.E. -->

# Backlog 1

## AO-D2P09C01 — Scrabanian Temple tube ejects Abe into a fatal loop

Reported by the player on 2026-12-09. In Scrabanian Temple, pause-screen code
`D2P09C01` (path 9, camera 1), enter the tube from the recent QuikSave. Abe
shoots out from the wrong location, falls back into the tube three times, then
hits a wall and dies. The tube should eject Abe from its intended outlet so the
player can continue.

The latest named save found, `Save 34` (08:10 local time), is in path 2,
camera 1. The reported QuikSave was held in memory and could not be inspected
because the game was no longer running.

**Fixed and verified on 2026-12-09.** A staged save at the camera 1 express well
reproduced three launches from its camera 2 outlet followed by a wall hit.
Abe survived the wall hit in the staged run. The outlet now ignores its own
entry trigger while Abe is descending from its launch. The fixed build
launched Abe once, landed him on the upper platform, and let him walk away
both before and after QuikLoad. The camera 1 local well and the camera 2
same-camera express route matched their baseline traces. The Windows Debug
build and engine tests passed.

## Oddysee save and load audit

Five open defects reproduced on `4f1c5716a` in staged copies on 2026-12-09.

### QuikLoad can crash while Abe is aiming a rock

In Stockyard Escape path 3, camera 3, hold Throw with a rock in inventory,
press F5 and F6 while still holding it, then release Throw. The crash dump
places the fault in `Motion_142_RockThrowStandingHold`. QuikLoad restores
the aiming motion without the rock it references. The crouching throw also
assumes that the held object exists.
[Abe.cpp](../../Source/AliveLibAO/Abe.cpp#L8648)

### Save and Restart Path can use a checkpoint from after the QuikSave

In `D2P09C01`, press F5 before the Sacred Stone, activate it, then press F6.
Abe returns to the earlier position. A named save still writes the later
checkpoint, and Restart Path sends Abe to that checkpoint. QuikLoad rewinds
live progress while retaining the later recovery snapshots.
[QuikSave.cpp](../../Source/AliveLibAO/QuikSave.cpp#L152)

### An invalid native save can take precedence over a valid retail save

Give paired `.json` and `.sav` files the same stem and make the JSON newer.
In the staged pair, the JSON pointed to a nonexistent camera 99 while the
retail file loaded camera 6 correctly on its own. The loader accepted the
JSON destination and skipped the retail fallback because parsing succeeded.
[SaveGame.cpp](../../Source/AliveLibAO/SaveGame.cpp#L655)

### Legacy JSON can lose saved switch progress

Load a legacy-format save at the completed Scrabanian Temple hub with all
eight trial switches in `save_buffer` and no `world` entry. The exit remains
closed. The same switches in `world` let Abe enter the chase. The named
world restore only reads the current representation.
[SaveGame.cpp](../../Source/AliveLibAO/SaveGame.cpp#L380)

### Keyboard Save can close the menu after a failed write

Block the intended save filename in a disposable game directory and confirm
the keyboard Save dialog. Gameplay resumes as on a successful save, but no
file is written. The keyboard handler discards the write result.
[PauseMenu.cpp](../../Source/AliveLibAO/PauseMenu.cpp#L479)
