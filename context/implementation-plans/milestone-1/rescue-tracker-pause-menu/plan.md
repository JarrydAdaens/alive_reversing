# Implementation plan — Render the pause-menu Mudokon rescue tracker

[Milestone 1, Story 9 (RES-02)](../../../milestones/milestone-1.md#story-9) owns delivery status.

## Objective

Show a compact, non-interactive icon for each Mudokon in the current rescue area inside the AO pause menu. Read [RES-01](../rescue-progress-by-area/plan.md) for data and [MOD-01](../mod-preferences/plan.md) for visibility.

## Implementation

1. Use the [rough yellow face and skull references](../../../dictations-tier-0/2026-11-29_oddysee-mod-design-stories/README.md#story-9-rescue-tracker-icons) for the saved and dead states. Refine or replace the rough icons as needed when preparing transparent resources through the fork's existing UI resource path. Derive the charcoal remaining-state silhouette from the saved face and check its contrast on black.
2. Measure the main [AO pause page](../../../../Source/AliveLibAO/PauseMenu.cpp) in logical coordinates, including navigation highlights, QuikLoad’s unavailable state, and all existing commands. Target roughly half the pause font height, preserve aspect ratios and wrap compact rows in saved/dead/remaining order. A short heading is optional if it helps identify the block.
3. Query the current area for the first pause frame and after restore. Draw exactly the returned totals for complete areas. Omit the block for a known zero-rescue area or when disabled. For incomplete legacy progress show **Rescue data unavailable for this save** as specified by [SAVE-01](../mod-timeline-save-restore/plan.md).
4. Keep rendering and resource ownership tied to the pause page. Existing pause navigation and save/load commands still use their current input and focus.

## Acceptance and verification

- Fresh RuptureFarms shows 28 visible silhouettes. A mixed 2/1/25 fixture shows the exact three counts. Compare secret-room and return visits and a known zero-rescue area.
- Capture the 28-icon case at original and supported display scales. All states are recognisable, with no overlap or scrolling. Exercise keyboard/controller navigation and selection highlights.
- Toggle visibility, record a rescue while hidden, re-enable, then load an earlier fixture. The first pause frame reflects the restored outcomes, or the agreed legacy message when data is incomplete.

## Continuity

Layout and state fixtures can start with RES-01 and MOD-01 interfaces and the supplied rough icons. Complete final icon preparation and verify legibility at the intended pause-menu size before closing the visual acceptance checks.
