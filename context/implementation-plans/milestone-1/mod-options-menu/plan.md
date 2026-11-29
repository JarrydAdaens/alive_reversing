# Implementation plan — Add the Oddysee Mod Options submenu

[Milestone 1, Story 14 (MOD-02)](../../../milestones/milestone-1.md#story-14) owns delivery status.

## Objective

Add a **Mod Options** entry to AO’s normal Options flow, with exactly three independently persisted checkboxes. The options take effect when the player returns to the parent view or resumes play.

| Checkbox | Checked | Unchecked |
| --- | --- | --- |
| Sacred Stone Checkpoints | Sacred Stones and their blue orb states | Classic trigger and original green checkpoint indicator |
| Speech Command Hints | Existing Abe and Slig GameSpeak hint UI | Hint UI hidden |
| Mudokon Rescue Tracker | Pause-menu rescue icons or legacy fallback | Tracker hidden |

## Implementation

1. Extend [MainMenu](../../../../Source/AliveLibAO/MainMenu.cpp) and its option state, button bounds, focus navigation and transition handling. At the inspected revision this screen exposes Controller and Sound. Existing display settings use [the engine settings path](../../../../Source/relive_lib/DisplaySettings.cpp). Place Mod Options beside the actual categories, including Video or Input if exposed on the target build. A separate Video menu is outside this story.
2. Use actual checked/unchecked visuals and separate focus feedback. Reuse the existing menu font, keyboard/controller actions and Back behavior. If multiple existing menu routes reach Options, use the same submenu and preference owner for all of them.
3. Bind to [MOD-01](../mod-preferences/plan.md), [RES-02](../rescue-tracker-pause-menu/plan.md), [CHK-02](../sacred-stone-checkpoints/plan.md) and [CHK-03](../sacred-stone-chanting-orbs/plan.md). Gate only [the existing hints](../../../../Source/AliveLibAO/GameSpeakHints.cpp) through their engine render/reset lifecycle. Keep input handling, controller remapping, actual GameSpeak, Chant and possession working. Apply each setting through the normal leave/resume path.
4. Keep ongoing rescue outcomes and checkpoint history valid in both modes. The submenu does not clear or capture the manual save slot or expose a QuikSave or master toggle.

## Acceptance and verification

- Verify the entry, exact labels, checked states on opening, focus and Back for keyboard and controller routes. Existing options remain reachable. Changes appear on return without restarting, and persist after relaunch.
- Exercise all eight on/off combinations with staged data. Confirm Abe and Slig can still speak and use Chant/possession with hints hidden. Confirm the tracker and shrines reappear with their current timeline state and classic checkpoint feedback works while Stones are off.
- Reopen Options after a loaded save and verify the same current settings. Check [SAVE-01](../mod-timeline-save-restore/plan.md) before declaring the three features release-ready.

## Continuity

Begin with tracing the existing Options transition and the GameSpeak hint lifecycle. Integrate the finished features at their stated dependency points. Record supported navigation routes and observed restart/persistence results.
