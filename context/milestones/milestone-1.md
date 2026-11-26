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
also tracks reported Oddysee save and respawn failures and verifies Exoddus save
and load behavior where it serves as the reference for Oddysee.

## Story Index

| # | Story | Type | Status |
| --- | --- | --- | --- |
| 1 | [Quick save and quick load in Oddysee](#story-1) | Feature | In progress |
| 2 | [Keep the Paramonian Temple route playable after loading](#story-2) | Bug | Done |
| 3 | [Restore Elum after a cross-path checkpoint death](#story-3) | Bug | Done |
| 4 | [Verify Exoddus save and load edge cases](#story-4) | Investigation | Partially verified |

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

<a id="story-2"></a>

### Story 2 — Keep the Paramonian Temple route playable after loading

On Windows, a player loaded a named save after entering the first door on the
right in the Paramonian Temple. The Paramite failed to trigger the mechanism by
the wheel and wooden structure, leaving Abe stuck. The same save worked in the
original executable according to the reporter. Use the report's log and screenshot
to recreate a staged save on the playable beta-based fork. [Upstream report #1691](https://github.com/AliveTeam/alive_reversing/issues/1691)

#### Acceptance

- Record the level, path, camera, save route, and state of the Paramite and wheel
  before saving. Compare the restored state with the equivalent original-game
  save where practical.
- After loading a save from before the trigger, the Paramite can activate the
  mechanism when Abe approaches. After loading a save from after the trigger,
  the route is still passable. Repeated loads leave the puzzle completable.

#### Verification

The Windows Debug test used stock Paramonian Temple path 2. The pause menu
wrote the camera 6 checkpoint before the trigger and camera 13 checkpoint
after it. After loading, the Paramite pressed switch 119 in camera 12 and
the stopper activated switch 120. All three post-trigger loads left the
route collision clear. Older beta JSON loaded, and a stock DeathDrop
returned Abe to the named checkpoint with the manual quick-save slot empty.
The reporter's save was unavailable. Comparison used the older R.E.L.I.V.E.
implementation's source. [Execution receipt](../_boss-runs/milestone-1-save-load/story-2.json)

<a id="story-3"></a>

### Story 3 — Restore Elum after a cross-path checkpoint death

Elum can fail to respawn after Abe activates a checkpoint and dies on a different
path. Upstream labels this an original-game bug. Identify a stock Oddysee route
that crosses a path boundary after a checkpoint with Elum present. [Upstream report #832](https://github.com/AliveTeam/alive_reversing/issues/832)

#### Acceptance

- With the manual quick-save slot empty, activate a checkpoint while Elum is
  present, cross into another path, and die before reaching a newer checkpoint.
- Abe returns to the checkpoint and Elum respawns where Abe can mount him and
  continue. Same-path checkpoint deaths still restore normally.

#### Verification

The current engine passed five stock Paramonia checkpoint cases with the
manual slot empty. Path 1, camera 5, zone 30 captured one Elum. Both returned
there after a same-path DeathDrop and after dying in path 2, camera 1 with
Elum following, left behind, or mounted. Abe could mount and ride after
restoring the on-foot checkpoint. A mounted checkpoint restored Elum as
the active controller and accepted ridden movement. The existing checkpoint
serializer passed this route without an engine change. The upstream report
does not identify its original route. [Execution receipt](../_boss-runs/milestone-1-save-load/story-3.json)

<a id="story-4"></a>

### Story 4 — Verify Exoddus save and load edge cases

Verify the Exoddus reference with the same engine build used for Oddysee. Open
reports describe an intermittent mine-car crash, a crash after repeated loads
on a custom level, and off-screen workers abandoning their lever jobs after a
restore. [Mine car #35](https://github.com/AliveTeam/alive_reversing/issues/35) · [Custom level #1551](https://github.com/AliveTeam/alive_reversing/issues/1551) · [Lever workers #1124](https://github.com/AliveTeam/alive_reversing/issues/1124)

#### Acceptance

- Repeat QuikSave and QuikLoad while riding a mine car and record whether the
  car remains controllable and the game stays responsive.
- Repeat the cycle on the reported Qt-editor level when a compatible map is
  available. Record the map, engine build, and cycle count. The report provides
  a screenshot, so the original map and exact sequence may need to be recovered.
- Use the lever-worker scenario from #1124 to compare QuikLoad, named load, and
  death. Record whether the off-screen Mudokon resumes pulling the lever.
- Compare any failure with the pinned Exoddus reference and record which ones
  reproduce on the current fork. Fix and retest regressions introduced by shared
  save/load changes in this milestone.

#### Verification

- Five stock Mines path 5, camera 2 sessions produced 120 successful
  mine-car reloads. Right drove the restored car on every cycle.
- The available edited Brewery map passed 24 F5/F6 cycles. The map, save,
  and sequence for the original Qt-editor report remain unavailable.
- In the reported Brewery fixture, the pinned Exoddus build reproduced
  off-screen lever failure after QuikLoad, named load, and death. Native
  beta saves reproduced it after QuikLoad and named load. The no-load beta
  control pulled the lever at 60 frames. The beta death fixture reached
  zero health after triggering a drill and produced no healthy respawn
  observation.
- The original-save beta import exposed separate portal and UXB reference
  faults. Native beta saves were used for the lever comparison. This
  investigation changes documentation and evidence.
  [Execution receipt](../_boss-runs/milestone-1-save-load/story-4.json)

## Dependencies

Use the verified Windows beta-based build with staged Steam data. Milestone 1
owns story status. Upstream issues provide the source reports.

| Story | Prerequisite and sequencing |
| --- | --- |
| 1 | Use the playable Oddysee build and the pinned Exoddus reference. |
| 2 | Reproduce on the playable fork before changing the named-load path. A comparable save can be created from local Oddysee data. |
| 3 | Establish the checkpoint-only behavior on a stock Oddysee route. Verify it again if Story 1 changes checkpoint or death behavior. |
| 4 | Run the current engine with staged Exoddus data. Check these cases when Story 1 or another fix changes shared save/load code. The custom-level case needs a compatible map. |

The Oddysee cases can be reproduced independently on the current build. The
scope of each fix depends on the reproduction and which behavior the reference
build shows.
