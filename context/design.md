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

## Oddysee mods

Milestone 1 adds three independent **Mod Options** checkboxes for Sacred Stone
Checkpoints, Speech Command Hints and Mudokon Rescue Tracker. The handoff defaults
enable all three, persist choices in application configuration and apply them
on leaving the submenu or resuming play. The existing Abe and Slig speech
overlay remains the feature behind the Speech Command Hints option.

Rescue tracking uses logical chapters that include their secret rooms. The
first RuptureFarms visit and Zulag 1 return have separate populations.
Stockyard Escape includes Free-fire Zone. The tracker records confirmed rescue
or loss for eligible Mudokons while hidden as well as while visible. The pause
menu shows saved, dead and remaining icons in that order. Legacy saves recover
area icons when the saved world and campaign counters establish the outcomes.
When exact area counts are unavailable, the menu shows the saved, dead and
remaining campaign totals. A known zero-rescue area shows campaign totals if
legacy rescue history is incomplete and otherwise omits the tracker.

Sacred Stones use four regional variants. Core also serves Monsaic Lines.
Industrial, Paramonia and Scrabania use their local materials. Stockyard
placements explicitly choose Industrial or Core. Abe activates an eligible
checkpoint by contacting the passable stone footprint. Dormant stones are
unlit. The single active automatic checkpoint has about three moving blue
chanting orbs and used stones have one very faint orb. Light stays on the
central stone and the art omits face/skull emblems and gold emission. Classic
mode uses the original trigger and green checkpoint feedback and continues
recording activation history.

Rescue outcomes and completeness, active automatic checkpoint identity and
activation history belong to the gameplay timeline. Camera objects and orb
animation derive from that state. Manual QuikSave and automatic checkpoint
recovery keep their existing roles. Restoring the world restores matching
metadata while keeping the player’s current preferences. Legacy saves remain
loadable through the existing supported routes.

[Story sequencing and plans](milestones/milestone-1.md#story-7) · [Source intake](dictations-tier-0/2026-11-29_oddysee-mod-design-stories.md)

## Gameplay testing harness

The planned harness runs an explicitly started campaign against staged Windows Oddysee data. An external supervisor retains progress when a game instance crashes. Fixtures can arrange game state directly. The first synthetic player uses ordinary controls and audiovisual feedback. A second pass uses the same player inputs with read-only engine observations. Verified native recordings support local regression runs without model calls.

Each campaign exercises exactly two effective gameplay configurations, all mods off and all mods on. Evidence ties each verified repair to its level, triggering sequence and tested build. [Milestone 2](milestones/milestone-2.md) owns the delivery criteria.

## Milestones Index

| Milestone | Outcome |
| --- | --- |
| [1. Oddysee quick save and quick load](milestones/milestone-1.md) | Save and resume during play, see GameSpeak and rescue progress, and choose Sacred Stone or classic checkpoints. |
| [2. Oddysee gameplay testing harness](milestones/milestone-2.md) | Run a finite campaign in both mod profiles and verify repairs with repeatable gameplay evidence. |
| [3. Upstream integration and issue triage](milestones/milestone-3.md) | Integrate open upstream pull requests with author attribution and ticket verified defects on the playable fork. |
