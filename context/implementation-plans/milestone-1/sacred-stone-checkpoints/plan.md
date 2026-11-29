# Implementation plan — Place Sacred Stones and activate them on contact

[Milestone 1, Story 11 (CHK-02)](../../../milestones/milestone-1.md#story-11) owns delivery status.

## Objective

Give each supported AO automatic checkpoint a visible, passable Sacred Stone when enabled. Abe’s physical contact with its footprint activates the existing eligible checkpoint. Classic mode keeps the original trigger and indicator. Both modes maintain the same logical checkpoint history.

## Current implementation

[Abe’s TLV collision handler](../../../../Source/AliveLibAO/Abe.cpp) handles `eContinuePoint`, guards eligibility, updates continue fields, calls `SaveGame::CaptureCheckpoint` and `QuikSave::SaveCheckpoint`, and emits the checkpoint-specific `ThrowableTotalIndicator`. [Map](../../../../Source/AliveLibAO/Map.cpp) also installs a recovery snapshot after named load. Treat that load-time installation as restore, with no new contact event.

## Implementation

1. Audit original Steam ContinuePoint TLVs and checkpoint execution in the staged data. Build a placement map keyed by stable TLV identity with any necessary context. Record variant, anchor, Abe’s gameplay plane, scale and contact footprint. Audit doors, ledges, camera edges, foreground/background and mounted travel. Assign Core or Industrial per Stockyard placement.
2. Prototype one placement using the anchor contract from [CHK-01](../sacred-stone-art/plan.md). Make the passable footprint readable before contact and accessible through the original route. Use the existing eligibility and recovery logic for both modes. In Sacred Stone mode align the actual contact check with the visible footprint. Verify contact evaluation on rapid traversal and when the option changes while Abe is already overlapping.
3. Maintain at most one active automatic checkpoint across the timeline and a history of previously activated identities. Supply the prospective state to the capture hooks so both checkpoint snapshots include the newly active identity. Commit the logical transition on successful checkpoint capture. Do not change manual-slot precedence or infer replacement rules from the intake. Agree on snapshot timing with [SAVE-01](../mod-timeline-save-restore/plan.md).
4. Tie object lifetime to the camera and AO settings from [MOD-01](../mod-preferences/plan.md). Suppress only the checkpoint-specific indicator in Sacred Stone mode. Pause/resume, camera reload, option changes and restored presentation leave activation to genuine eligible traversal. Expose state to [CHK-03](../sacred-stone-chanting-orbs/plan.md).

## Acceptance and verification

- A representative shrine is visible before contact. Eligible contact captures once. Hovering, reloading, entering pause, switching modes and failed/ineligible activation do not create extra saves. Test an older checkpoint under the existing reactivation rule.
- Activate A and B across cameras. B is active, A is used and B’s checkpoint snapshot restores B as active. Test one playable placement per variant and each unusual trigger class, including Elum where relevant.
- Verify every supported checkpoint has an audited placement. Record unresolved placements before release. Confirm traversal, collision and checkpoint recovery still work with the option off and the original green indicator appears. Re-enable to recover the visual history without saving.

## Continuity

Begin with the ContinuePoint inventory and one in-game prototype. Placement completeness depends on the staged original game data and tested variant anchors. Recovery and rollback acceptance depend on SAVE-01.
