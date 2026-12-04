---
name: milestone-2-native-replay
description: Prove bounded Oddysee replay with repeatable outcomes.
---

# Implementation plan — Native Oddysee replay

[Milestone 2 H2](../../../milestones/milestone-2.md#h2) owns delivery status.

## Objective

Reuse the native recorder with an explicit Oddysee test profile. Capture inputs and meaningful checkpoints on an ordered clock that continues across pauses and restored game frames. Replay the same segment at normal and accelerated speed, with the first divergence reported.

## Acceptance

- A representative segment visits multiple cameras and exercises death, retry, menu input and restoration.
- Independent assertions agree across repeated normal and accelerated playback. Playback has a bounded result and records the location and nature of the first mismatch.
- Simultaneous, held and released inputs survive recording. Playback isolates live devices and separately staged instances. Evidence identifies mapped and normal input paths.
- The Windows Debug build and engine suite pass. Shared changes receive an Exoddus compatibility check when the data and launcher are available.

## Implementation and continuity

1. Preserve ordinary AO and AE startup and supported legacy playback while extending the recorder for explicit Oddysee test sessions.
2. Rebuild the active checkout. Use the retained H0 terminal save and trusted conversion if a named fixture is needed. Keep game data and captures in disposable local stages.
3. Record the segment, retain its start recipe and independently checked expectations, replay it at both speeds, and deliberately exercise a divergence. Measure replay steps per elapsed second.
4. Preserve build hashes, coverage and limits in the harness evidence. Update the milestone after reviewing observed results.

Resumed from `af014a6fe` on `jarryd/main`. The H0 and H1 receipt commits are ancestors. The earlier build outputs and local fixture material are under `build/from-alive_reversing-beta` in this checkout. The relocated CMake cache refers to a different source directory. A separate Debug build was configured under `%TEMP%/relive-milestone-2-af014a6fe` because the workspace drive had 1.1 GB free.

The archived H1 executable reproduced the H0 result on this PC in [the local report](../../../../harness/oddysee-gameplay/runs/f7337ece21084a3dab2c9cb7b88636d9/report.json). The supplied build hash is `d69bac91b687c8bae6148b440bf00bb4ed1c0aa7f3a0f2fed18a67696db1d823`. The report's source revision identifies the current checkout as observed during the rerun.

The [Paramonia replay](../../../../harness/oddysee-gameplay/evidence/paramonia/AO-PARAMONIA-REPLAY.md)
matched seven ordered checkpoints across three overlapping playbacks. The
uncapped process took 3.259 seconds compared with 20.935 seconds at 30 FPS.
The first altered state failed at step 2, byte 126. A malformed named fixture
failed capture without a completion marker. Windows Debug game and engine
test targets built and all 153 enabled tests passed. Strict recordings use
the keyboard path. Physical controller mapping and a scored Exoddus save/load
smoke check are open verification work.

[H2 completion receipt](../../../_boss-runs/milestone-2-gameplay-harness/h2.json)
