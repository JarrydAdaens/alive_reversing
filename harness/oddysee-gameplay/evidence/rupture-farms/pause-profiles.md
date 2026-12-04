# RuptureFarms pause menu under both profiles

The matching [keyboard sequence](../../scenarios/rupturefarms-pause-profile-keys.json)
chose Begin, opened the pause menu in the first camera and returned to play.
Both rendered captures on the Windows Debug build `dd1f2e24` matched the
[pause checkpoints](../../scenarios/rupturefarms-pause-profile-expectations.json).

| Profile | Rendered frame at step 570 | Local report |
| --- | --- | --- |
| Vanilla | Both QuikSave and QuikLoad are dimmed. The right side of the pause menu is empty. | [Capture](../../runs/replay-ea02dcec16c5457585aa6eabeb69229c/report.json) |
| All-mods | QuikSave is enabled and QuikLoad is dimmed with an empty slot. The 28-icon rescue tracker appears on the right. | [Capture](../../runs/replay-5e5839d424b942a8a26c257481d547fa/report.json) |

The observations come from the raw `ao-capture-570.bmp` in each disposable
stage. The respective SHA-256 values are
`a85a498bc30f85021e088ad4615195080594eec00a8b6b435438d319b82543c5` and
`3d045147799d8f86d6b578b5cd7fe377d1447689fd8cd2d1d62c3f1676f74537`.
Changes to rescue counts and checkpoint recovery of the tracker still need
gameplay checks.

## First Sacred Stone presentation

The [checkpoint keyboard sequence](../../scenarios/rupturefarms-first-stone-profile-keys.json)
also starts from Begin and walks right from the initial position. On
`dd1f2e24`, the all-mods frames show the Sacred Stone frame and suspended
ring in the opening barrel corridor. Abe walks through the placement and
continues past it. Vanilla shows the same corridor and matching initial
movement with the Sacred Stone art absent. These captures establish
presentation and traversal. Checkpoint replacement and activation state
changes still need a dedicated case.

| Profile | Evidence at step 535 | Report |
| --- | --- | --- |
| Vanilla | `6703467651e6267101e2fa7787bb88417c12ed22568a39a9a97002ad004ec97a` | [Capture](../../runs/replay-3305063f68bd4d649af18ce9ea96dfa6/report.json) |
| All-mods | `51718012ae4d095596589edd8ae23c5c80f0e067730ea510d6d578dd084a007f` | [Capture](../../runs/replay-cb5207422be4441c8ec46da9a8a1cc28/report.json) |
