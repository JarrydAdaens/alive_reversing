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
because the game was no longer running. The room data lists an express well
and a local well at different positions. Identify which one triggers the
sequence and compare its outlet and launch trajectory before and after
QuikLoad when reproducing the report.
