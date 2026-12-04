---
name: milestone-2-fixture-coverage
description: Track authored screens, gameplay interactions, saves and mod behavior.
---

# Implementation plan — Oddysee fixture coverage

[Milestone 2 H4](../../../milestones/milestone-2.md#h4) owns delivery status.

## Objective

Inventory cameras and terrain-authored object types from the verified stock conversion. Add runtime-spawned gameplay types and feature checks from the engine and runtime readback. Record visits, interactions, profile-specific outcomes and unknown reachability.

## Implementation and checks

1. Index the AO converted level/path/camera files with a content fingerprint. Preserve the source camera identity and authored token for each object. Audit authored entries for unreachable content and identify secrets from played routes.
2. Map dynamic gameplay types that need separate checks, including thrown rocks, explosions and spawner outputs. Track a gap until an assertion observes the interaction.
3. Rerun the Paramonia timings and cleanup after blast exposure for Abe and a Slig, the Stockyard rock-sack path including pickup and throw, and the lift and visibility cases from the [Milestone 1 execution record](../../milestone-1/oddysee-quiksave/plan.md#evidence-and-execution-record).
4. Check QuikSave controls, slot replacement, death and named recovery, pause-menu actions, compatibility, repeat loads and moving-object attachments. Verify each built-in feature in both profiles. Bind evidence to the tested build, profile and start recipe.

The [inventory command](../../../../harness/oddysee-gameplay/coverage_inventory.py)
found 74 paths, 603 numbered cameras, five unnamed grid entries and 5,032
authored objects across 93 object tokens in the retained H0 conversion. Both
profile logs listed the same five mod keys. Results are in the local
`build/milestone-2-coverage-inventory.json`. The passed campaign recordings
matched the indexed conversion and observed nine numbered cameras in
vanilla and eleven in all-mods, including three menu cameras per profile.
Further reachability and interaction coverage remain open.

The vanilla Paramonia capture on build `36933da0` reached the named start,
mine death and a live checkpoint retry. Its world frame returned to 1 at
step 320. It recorded no second rewind after the same F6 input used by the
all-mods capture. The [vanilla report](../../../../harness/oddysee-gameplay/runs/replay-18ef48cd19d14033af576961e0d55744/report.json)
contains the effective settings and state trace.

The separate armed-mine case reproduced a save defect. On build `bd61f225`,
the same scripted slap and F5 at step 92 were followed by either continued
play or F6 at step 115. The [control](../../../../harness/oddysee-gameplay/runs/replay-03d7a28ef3cc4287bc5c067d43d75666/report.json)
died to the blast at step 167. The [F6 run](../../../../harness/oddysee-gameplay/runs/replay-0e02b43651824eb99b41744532e998c2/report.json)
restored world frame 83 at step 116 and completed at step 350 without the
expected death. The worker should preserve the static timed mine's armed
state and keep the existing moving-bomb restore compatible.

The repaired build `dd1f2e24` reproduced the saved deadline in normal and
uncapped playback and passed repeated F6 and the Scrabania moving-bomb
compatibility case. The recorded Slig took damage at the original deadline.
The mine, blast and Slig were removed when expected. The two rendered
pause-menu checks showed the rescue tracker and QuikSave availability under
both profiles. [Mine evidence](../../../../harness/oddysee-gameplay/evidence/paramonia/AO-PARAMONIA-002.md)
· [Pause profile evidence](../../../../harness/oddysee-gameplay/evidence/rupture-farms/pause-profiles.md)

The Stockyard Escape path 3, camera 3 capture reached its empty-inventory
start and failed to serialize runtime type 7197, `eThrowableArray`. The AO
recorder now uses the original type zero for that object. The matched
capture passed on `cdd385a2`. The all-mods capture and three playbacks also
passed a longer sequence. The read-only object check confirmed the rock's
creation, pickup, consumption and flight in both profiles.
[Stockyard evidence](../../../../harness/oddysee-gameplay/evidence/stockyard/rock-sack-replay.md)

The retained Milestone 1 observer was rebuilt from the same engine source
inputs with temporary fixture hooks. Its observer executable SHA-256 was
`8e48eb11adf628401d403ecd6728cea5570ff11c089693a7fb6f90e3e6e496c8`.
It verified repeat loads and resumed movement on a moving lift with Abe,
mounted Elum, and a possessed Slig using all-mods. The mounted respawn
fixture reached the stock checkpoint and returned to controllable Elum in
vanilla. Its earlier all-mods attempt stopped at the stock checkpoint
precondition because Sacred Stone checkpoints were enabled.
[Lift checks](../../../../harness/oddysee-gameplay/runs/m2-lift-visibility-observer/report.json)
· [Vanilla mounted recovery](../../../../harness/oddysee-gameplay/runs/m2-mounted-vanilla-observer/respawn.txt)

On that observer, Exoddus restored Abe's invisibility on the first loaded
render and the effect expired. The imported #333 save restored the two
Mudokons on their lift, but the observer produced no verdict after
requesting QuikLoad of the subsequent snapshot. That case remains
inconclusive. [Visibility](../../../../harness/oddysee-gameplay/runs/m2-lift-visibility-observer/ae-invisible.txt)
· [Imported lift attempt](../../../../harness/oddysee-gameplay/runs/m2-lift-visibility-observer/ae-333.txt)
