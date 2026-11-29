# Implementation plan — Track Mudokon rescue progress by area

[Milestone 1, Story 8 (RES-01)](../../../milestones/milestone-1.md#story-8) owns delivery status.

## Objective

Expose saved, dead and remaining counts plus completeness for each logical rescue area, including its secret rooms. Track outcomes while the pause-menu display is hidden. Preserve retail rescue rules, counters, AI and endings.

## Current implementation

[AO Mudokon](../../../../Source/AliveLibAO/Mudokon.cpp) holds a TLV GUID and contains existing rescue and death count paths. Inspect the rescue completion and object destruction paths together. The [shared AO factory](../../../../Source/relive_lib/Factory.cpp) also handles explicit losses through `KillUnsavedMudsAO`. The overall counters and saved TLV flags provide evidence but must prove exact area outcomes before being used for reconstruction.

## Implementation

1. Inventory TLVs and traversal transitions from staged original Steam data. Map level/path/camera or transition context to logical areas, including secret rooms and zero-rescue areas. Distinguish first RuptureFarms and the Zulag 1 return. Group Stockyard Escape and Free-fire Zone. Allow either temple order.
2. Reconcile each chapter with [the expected counts](../../../dictations-tier-0/2026-11-29_oddysee-mod-design-stories.md#appendix-a--original-game-rescue-populations). Audit native helpers, duplicate or reused map entries, and any rescuable class outside the main Mudokon class. Prove stable TLV GUIDs across unload, restore and fresh conversion for supported content before adopting them as keys. Include visit or chapter where needed.
3. Reuse authoritative outcomes where sufficient. Otherwise keep a minimal roster-keyed timeline record and observe confirmed rescue, final death and explicit loss. For a bulk loss, identify the affected roster members on evidence from the rule and map. Preserve mutually exclusive, idempotent outcomes and ignore ordinary unload or actor removal following rescue.
4. Expose a read-only area query for [RES-02](../rescue-tracker-pause-menu/plan.md), and snapshot data and completeness for [SAVE-01](../mod-timeline-save-restore/plan.md). Unknown supported data must stay distinguishable from a verified zero-rescue area.

## Acceptance and verification

- The roster reconciles to 99 unique eligible Mudokons with the expected counts per chapter. Keep evidence by map identity, with game data outside Git. Investigate discrepancies before accepting the roster.
- Fresh RuptureFarms gives 0 saved, 0 dead and 28 remaining. Two rescues and one confirmed death give 2/1/25. Verify repeat notifications, unload, rescue removal, native helpers, a secret-room round trip and first/return separation.
- Query results remain correct with the tracker disabled. For complete areas, counts sum to the roster total. Verify explicit losses only where gameplay applies them.
- Use focused model tests and in-game fixtures with the [active Windows build](../../../../AGENTS.md#commands-and-constraints). [SAVE-01](../mod-timeline-save-restore/plan.md) verifies rollback before release.

## Continuity

Start with the staged map inventory and the real rescue/death lifecycle. The 99 count is a campaign target supplied by the handoff. Per-member identities and eligibility still need local verification.
