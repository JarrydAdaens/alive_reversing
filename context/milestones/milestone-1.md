---
name: milestone-1
description: Deliver quick save and quick load in Oddysee.
metadata:
  version: "3.0"
  agentic_rails_source_version: "3.0"
  owner: "Jarryd Adaens"
  repo: "alive_reversing"
---
<!-- Adapted from the Agentic Rails context starter for R.E.L.I.V.E. -->

# Milestone 1 — Oddysee quick save and quick load

Let the player retry a section from a point they chose during play. This milestone
tracks the status of the feature.

## Story Index

| # | Story | Type | Status |
| --- | --- | --- | --- |
| 1 | [Quick save and quick load in Oddysee](#story-1) | Feature | In progress |

## Stories

<a id="story-1"></a>

### Story 1 — Quick save and quick load in Oddysee

As a player of the original Steam release of Abe’s Oddysee, I want
Exoddus-style QuikSave and QuikLoad so I can retry a section from the state I
saved, including after Abe dies.

An upstream player requested the same feature to improve Oddysee’s playability.
[AliveTeam feature request #1689](https://github.com/AliveTeam/alive_reversing/issues/1689)

[Implementation plan](../implementation-plans/milestone-1/oddysee-quiksave/plan.md)
contains the source reference, reuse findings, restore design, verification matrix,
and upstream contribution notes.

#### Reuse findings

- AliveTeam’s `beta` at `155ae1d2637f21ae4762b012f6585acb4b962a41` already
  handles F5/F6 in Oddysee. It snapshots Abe, world state, switches, map-entry
  flags, and supported live objects. Upstream Windows x64 CI passed. The local
  playtest verified F5/F6, slot overwrite, and restoration from the adjacent room.
  [Source](https://github.com/AliveTeam/alive_reversing/blob/155ae1d2637f21ae4762b012f6585acb4b962a41/Source/AliveLibAO/QuikSave.cpp#L79-L138) · [Playtest record](../implementation-plans/milestone-1/oddysee-quiksave/plan.md#evidence-and-execution-record)
- Three agents checked 417 public branch heads across 52 accessible forks and
  descendants on 2026-11-26. Two additional listings returned 404. Sean Horton’s
  `audio` branch inherits the beta implementation. MrSapps’s related branches
  include an automation variant. [Sean Horton’s branch](https://github.com/sean-horton/alive_reversing/tree/0a67b300a43c6a0f05a35c0fc53653e0f60223b0) · [MrSapps’s automation branch](https://github.com/MrSapps/alive_reversing/tree/4da137865efc30af780fb42e1de8d38a2543a8b6)
- The upstream beta restores a separate checkpoint on death, has no dedicated pause-menu
  QuikSave or QuikLoad actions, and writes named saves as JSON. Continue the staged
  playtest on the beta-based fork to check which gaps remain.
  [Beta evaluation steps](../implementation-plans/milestone-1/oddysee-quiksave/plan.md#0-evaluate-the-existing-beta)

The fork's pause menu now offers QuikSave and QuikLoad. The Windows playtest
verified both directions of interoperability with F5/F6 and the empty-slot
state. [Playtest record](../implementation-plans/milestone-1/oddysee-quiksave/plan.md#evidence-and-execution-record)

#### Acceptance

- F5 and the pause menu capture one live session snapshot. F6 and the menu
  restore that same snapshot. A newer QuikSave replaces it.
- Save mid-jump, change the room, then QuikLoad and repeat by dying. Abe resumes
  the saved motion with gameplay objects, switches, and progress restored.
- A later automatic checkpoint replaces the active snapshot as in Exoddus.
  Restart Path recovers from a QuikSave in a trapped state.
- Existing Oddysee named saves remain compatible with the original executable
  and the mod. Use the original checkpoint path when no usable live snapshot
  is available. Verify Exoddus QuikSave and QuikLoad if shared code changes.
- Verify the Windows build with the original Steam data and launch it through a
  separate executable.

## Dependencies

Playtesting requires a runnable R.E.L.I.V.E. build and local Oddysee game data.
The plan first evaluates upstream’s Oddysee QuikSave on `beta`. The pinned
Exoddus source remains the parity reference. Direct retail comparison can check
timing and edition differences when Exoddus data is available.
