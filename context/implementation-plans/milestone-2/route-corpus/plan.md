---
name: milestone-2-route-corpus
description: Acquire, record and verify the first Oddysee routes.
---

# Implementation plan — Oddysee route corpus

[Milestone 2 H3](../../../milestones/milestone-2.md#h3) owns delivery status.

## Objective

Build runnable native routes with source lineage, supported starts, expectations and explicit coverage. Use rendered player feedback and normal inputs to author the first native route. Use engine state for the independent playback check.

## Implementation and checks

1. Check for existing native replays. Verify the retained PlayStation BK2 hashes and parse their controller columns by name. Adapt a short prefix against the native timing and capture its first mismatch or matched checkpoint.
2. Retain ordinary completion, all rescues, maximum achievable casualties, speed and imperfect play as distinct objectives. Map guide and movie sources to each planned segment. Preserve authored failures and revisions of each recording.
3. Record the first native traversal from New Game using visual or audio feedback and player navigation. Prove its checkpoints on local native playback, with the build and input backend identified.
4. Classify completed endings, partial traversals, independently staged starts and remaining gaps from the actual evidence.

## Record routes during normal play

Use the [H0 controller recorder](../controller-recording/plan.md) to collect the
owner's human route. Check linked chunks continuously from New Game and replay
selected chunks as fixtures. If a checkpoint alone cannot reproduce the
recorded world state, use the validated input prefix to reconstruct the start.
Record which method each fixture needs. Add reviewed, replay-verified chunks
and expectations to the repository. The synthetic route keeps its own
acceptance criteria. Exoddus follows verification of its input, save and
respawn behavior.

## Prior route evidence

The local TASMovies checked at resume are the [all-rescue publication](https://tasvideos.org/7048M) and the [maximum-casualties submission](https://tasvideos.org/10130S). The former contains 228,636 Octoshock input rows with Cross first pressed at index 957. The latter contains 191,348 Nymashock rows with Cross first pressed at index 992. Both use USA v1.0 and BizHawk 2.11. The retained archives match the recorded hashes in the [run briefing](../../../_boss-runs/milestone-2-gameplay-harness/briefing.md#inputs-checked-during-h0). A fresh Windows recording window was identified in a disposable stage. A Computer Use capture timed out before providing a frame.

The [route corpus](../../../../harness/oddysee-gameplay/routes/README.md)
records the bounded BK2 start adaptation, visually authored fresh-start
prefixes, matched first-secret recorder fix and profile evidence. The native
opening extends through the Packaging doors to the mine room, with a separate
synthetic death and checkpoint recovery branch. The five route objectives
still need complete traversal or the indicated source adaptation.

The next [vanilla opening revision](../../../../harness/oddysee-gameplay/runs/h3-rupturefarms-gate-v3-score/report.json)
clears the mine gap and reaches the electric gate lever alive. A fresh
capture and uncapped replay matched eight checkpoints through step 2370.
The gate remained active at the stopping point. Continue from this
recorded opening when adapting later screens.

Subsequent authoring attempts tested the room's visible Ctrl prompt, both
standing positions, and walking and running towards the gate on
`cdd385a2`. The captured attempts still ended in the gate room. The
latest run showed Abe sprinting towards the active arcs at step 2485.
The inputs and frames are retained in the local
`build/h2-replay-probes/ordinary-gate-lever-v*.json` and
`build/h2-replay-probes/visuals/ordinary-gate-lever-v*/` files. The next
route check is to confirm the switch has disabled the gate before trying
to cross.
