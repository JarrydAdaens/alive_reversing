---
name: design
description: Project purpose and maintained architecture decisions.
metadata:
  version: "4.0"
  agentic_rails_source_version: "4.0"
  owner: "Jarryd Adaens"
  repo: "alive_reversing"
---
<!-- Adapted from the Agentic Rails context starter for R.E.L.I.V.E. -->

# R.E.L.I.V.E. design

This fork of R.E.L.I.V.E. is for playing Oddworld: Abe's Oddysee with quick save and quick load.

## Engine layout

- The [standalone launcher](../Source/relive/Exe.cpp) selects a game based on its arguments and the data available in the working directory.
- [AliveLibAO](../Source/AliveLibAO/) owns Oddysee gameplay, including [quick save and quick load](../Source/AliveLibAO/QuikSave.cpp), [named saves](../Source/AliveLibAO/SaveGame.cpp), and the [pause menu](../Source/AliveLibAO/PauseMenu.cpp).
- [AliveLibAE](../Source/AliveLibAE/) owns Exoddus gameplay and its existing [quick save implementation](../Source/AliveLibAE/QuikSave.cpp).
- [relive_lib](../Source/relive_lib/) contains shared engine code and builds both games. The [SDL3 launcher](../Source/relive/CMakeLists.txt) links that library.

Build, test, and run commands are in [AGENTS.md](../AGENTS.md#commands-and-constraints).

## Milestones Index

| Milestone | Outcome |
| --- | --- |
| [1. Oddysee quick save and quick load](milestones/milestone-1.md) | Save during play and resume from that point on demand. |
