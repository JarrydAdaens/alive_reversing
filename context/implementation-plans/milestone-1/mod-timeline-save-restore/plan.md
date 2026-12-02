# Implementation plan — Restore rescue and Sacred Stone timelines

[Milestone 1, Story 13 (SAVE-01)](../../../milestones/milestone-1.md#story-13) owns delivery status.

## Objective

Capture and restore rescue outcomes and completeness, active automatic checkpoint identity and activation history with each supported AO gameplay state. Restore metadata before the matching UI and shrine effects render. Preferences and particle phase have independent lifetimes.

## Current implementation and scope decisions

- [QuikSave](../../../../Source/AliveLibAO/QuikSave.cpp) has separate manual and checkpoint world records. `DoQuicksave` writes the manual slot, `LoadActive` reads it, and [Abe’s death respawn](../../../../Source/AliveLibAO/Abe.cpp) calls `RestoreCheckpoint`. The current `SaveCheckpoint` writes checkpoint fields independently of the manual slot. Verify this on the executable with both states present.
- [The AO pause menu](../../../../Source/AliveLibAO/PauseMenu.cpp) has no separate Restart Path command at the inspected revision. The recovery baseline exists in the checkpoint record. Cover that baseline through the existing AO recovery route, and any Restart Path route already present at execution time. A new command or precedence change belongs to Story 1 if adopted.
- [SaveGame](../../../../Source/AliveLibAO/SaveGame.cpp) writes named checkpoint JSON with optional world data in [AOSaveSerialization](../../../../Source/relive_lib/data_conversion/AOSaveSerialization.hpp). The [retail converter](../../../../Source/relive_lib/data_conversion/AOSaveConverter.cpp) imports the original binary format. Preserve that import and leave retail bytes intact. Native fork JSON continues to use its existing format and checkpoint semantics. Retail-readable native export remains a separate Story 1 issue.

## Implementation

1. Use [RES-01](../rescue-progress-by-area/plan.md) and [CHK-02](../sacred-stone-checkpoints/plan.md) to define one AO-only snapshot value. Audit the scope of each route, including manual capture and load, checkpoint capture and death, named capture and load, any restart path, and genuinely new game. Bind metadata to the same record and timing as the world.
2. Carry metadata separately for the manual slot and recovery snapshot. At checkpoint contact, capture the prospective new identity with the rest of the snapshot. Apply the selected record with the restored world and rebuild shrine/effect objects through camera loading. A named load’s recovery seed must copy the restored timeline rather than treat the seed as a shrine visit.
3. Add versioned optional fields through existing named JSON serialization after checking older readers. A sidecar is only needed if the existing extension path proves unsuitable. In that case bind it to the exact save contents and version, including overwrite and copy handling.
4. If metadata is missing, invalid or unsupported, keep the world loadable. Reconstruct exact outcomes and identities supported by save and map evidence. A reliably known checkpoint can appear active. Unknown older visits appear dormant. Retain incomplete rescue history across later saves and follow the [rescue tracker design](../../../design.md#oddysee-mods) for display. Clear mod timeline state on a genuinely new playthrough.

## Acceptance and verification

- QuikSave, rescue and/or lose a Mudokon inside one checkpoint span, then QuikLoad by hotkey and pause menu. Both restore the captured results. Use an explicitly retained fixture for cross-checkpoint rollback, including a later-changed active identity and visited history.
- With both manual and recovery snapshots populated at distinct points, confirm death restores metadata from the snapshot the existing executable chooses. Check checkpoint capture, recovery, any existing Restart Path action and a new game. Repeat with toggles off, then re-enable.
- Verify named JSON with metadata, older fork JSON and imported retail binary fixtures. Exercise missing and unsupported metadata, a known checkpoint without known history, incomplete rescue data and a transition to a fully tracked chapter. Repeated restores produce no duplicate objects/effects. Keep staged fixtures and personal saves outside Git.

The legacy tracker fix passed the Debug engine suite and the stock 99-worker
roster check. Regression tests cover rehydrating nine older RuptureFarms
rescues, recording and rolling back a later loss, and distinguishing a complete
untouched temple from a partial or ambiguous saved world. A read-only check of
older gameplay saves confirmed matching stock TLV identities and retained
campaign totals. The desktop capture timed out before the pause menu could be
inspected.
- Run the active branch’s [Windows build and engine tests](../../../../AGENTS.md#commands-and-constraints). Use focused round-trip and fallback checks and in-game lifecycle fixtures. If shared behavior changes, rerun the corresponding Exoddus cases.

## Continuity

Start by tracing snapshot selection at runtime and reproducing named-load recovery with staged saves. Source inspection established separate slots, native JSON and the current pause-menu entries. It did not verify the updated metadata or the full Story 1 parity matrix.
