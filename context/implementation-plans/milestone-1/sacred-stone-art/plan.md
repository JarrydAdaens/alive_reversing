# Implementation plan — Prepare four Sacred Stone variants

[Milestone 1, Story 10 (CHK-01)](../../../milestones/milestone-1.md#story-10) owns delivery status.

## Objective

Create four original, transparent checkpoint resources for AO. Use the broad silhouette of a suspended stone, hand-built frame and bindings. Keep an open centre for the state effect in [CHK-03](../sacred-stone-chanting-orbs/plan.md).

| Variant | Placement direction | Materials |
| --- | --- | --- |
| Core Sacred Stone | Monsaic Lines and appropriate natural areas | Carved stone, scavenged wood and handmade bindings |
| Industrial | RuptureFarms, Zulags, Boardroom and industrial Stockyard placements | Salvaged pipes and metal, rubbish, bones, chains and lashings |
| Paramonia | Paramonia, temple and nest | Weathered stone, wood, moss and vines |
| Scrabania | Scrabania, temple and nest | Eroded stone, dust, dry bindings and sun-bleached materials |

Use the [Sacred Stone archive reference](../../../dictations-tier-0/2026-11-29_oddysee-mod-design-stories/sacred-stone-archive-reference.jpg) for construction cues and the [early concept sheet](../../../dictations-tier-0/2026-11-29_oddysee-mod-design-stories/checkpoint-concept-sheet.png) for regional material cues. Use the written corrections in [the design](../../../design.md#oddysee-mods). All variants use unlit base art and omit face/skull emblems and gold emission. Stockyard placements select Industrial or Core explicitly in [CHK-02](../sacred-stone-checkpoints/plan.md).

## Implementation

1. Prove one asset through [ResourceManagerWrapper’s mod resource search path](../../../../Source/relive_lib/ResourceManagerWrapper.cpp) and the AO animation/render path. Establish transparency, gameplay scale, ground anchor, render layer and a centre anchor for the orbs.
2. Author and import the four variants, keeping original game data outside the repository. Record asset provenance. Share dimensions and anchors with CHK-02 and CHK-03 before full placement work.
3. Capture original-scale playable views against factory, natural, Paramonian and Scrabanian backgrounds. Verify details remain legible and the simulated lighting can reach the stone without painting a halo across the scene.

## Acceptance and continuity

- Exactly four usable resources. Monsaic uses Core. Industrial reads as scavenged factory material, Paramonia as mossy and Scrabania as dusty and weathered. The family silhouette and distinct materials read at gameplay scale.
- Preview all variants with stable anchors and appropriate depth/alpha. All base sprites omit faces, skulls and gold emission. Verify one representative in-game placement per variant with CHK-02.
- Start with the imported Core prototype and share its measured anchor before placing the other variants. The attached archive image is a concept reference. Inspect the linked Library original only if more detail is needed.
