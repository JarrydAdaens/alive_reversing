# Implementation plan — Show Sacred Stone state with chanting orbs

[Milestone 1, Story 12 (CHK-03)](../../../milestones/milestone-1.md#story-12) owns delivery status.

## Objective

Drive one cosmetic effect from [CHK-02](../sacred-stone-checkpoints/plan.md)’s checkpoint state. Dormant has no orbs or emitted light, active has about three moving blue chanting orbs, and used has one very faint moving orb. Light stays dim and confined to the suspended stone.

## Implementation

1. Inspect the AO resource entries for `ChantOrb_Particle` and `ChantOrb_Particle_Small` in [AnimResources](../../../../Source/relive_lib/AnimResources.cpp), [OrbWhirlWindParticle](../../../../Source/relive_lib/OrbWhirlWindParticle.cpp) and the [camera animation loader](../../../../Source/relive_lib/ResourceManagerWrapper.cpp). Reuse the visual resource if it fits the intended size and all target environments.
2. Attach cosmetic animation to the centre anchor from [CHK-01](../sacred-stone-art/plan.md). Derive intensity, motion and orb count from current logical state. Use local cosmetic animation timing and keep gameplay randomness, Chant events, possession, portal, enemy and power logic independent of this effect.
3. Use the shrine’s camera and render lifetime. Hide or release the entire effect with the shrine. Recreate it from logical state after load and pause without storing phase or adding sound. Allow a short transition where current state stays readable.

## Acceptance and verification

- Take in-game captures of all three states in each environment. Check a subtle blue contribution on the stone, exact dormant absence, about three active orbs and one clearly weaker used orb. Exclude a halo, gold emission and face/skull graphics.
- After A then B, verify A dims when revisited. Test pause and resume, toggling, repeated camera loads and retained-save restoration with no duplicate or orphan effects.
- Compare representative nearby gameplay around the decorative effect and real Chant. Shrines produce no Chant gameplay reactions and use no gameplay random calls.

## Continuity

Develop the cosmetic effect against a fixture once CHK-02 exposes its state and anchor. Finish with staged in-game comparison across the four variants and the restoration checks in [SAVE-01](../mod-timeline-save-restore/plan.md).
