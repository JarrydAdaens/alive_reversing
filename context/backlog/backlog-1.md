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
