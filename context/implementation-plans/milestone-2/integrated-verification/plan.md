---
name: milestone-2-integrated-verification
description: Verify one integrated Oddysee build under both milestone profiles.
---

# Implementation plan — Integrated verification

[Milestone 2 H6](../../../milestones/milestone-2.md#h6) owns delivery status.

## Objective

Run the required corpus, gameplay fixtures and regression checks in the two
effective profiles. Record the exact executable and dependency hashes, source
revision and any build-input diff, scenario inputs, outcomes and gaps.

## Execution

1. Build the Windows Debug game and tests from one integrated source snapshot.
   Run CTest with the matching SDL3 DLL. Preserve the executable until all
   scenarios using it finish. Fingerprint staged game data and fixture starts.
   On this host MSBuild left the old executable in place after rebuilding
   `relive_lib`. Move the previous generated executable aside within the
   temporary build before relinking and check the final hash.
2. Run both-profile named-restore and rendered fixture checks. Replay the
   available corpus and keep scene starts, death or load paths and later fixture
   starts visible at their actual coverage. Check the feature scenarios in
   each profile and record outcomes behind blocked route prerequisites.
3. For shared changes, open a staged Exoddus legacy recording and confirm the
   required QuikSave, QuikLoad and death behavior where the scenario can be
   staged against this build.
4. Report counts for passed, failed, blocked, inconclusive and unrun cases
   alongside the testing profile, build identity and references to fix
   commits. A full route requires observed New Game through ending.

The Windows Debug builds `bd61f225` and `cdd385a2` opened the same legacy
Exoddus recording in an SDL3 playback window. Exoddus save, load and death
behavior still need verification on the integrated build.
[Preliminary smoke](../../../../harness/oddysee-gameplay/runs/ae-ordinary-start-f00892f726e54d379d82bd0b59c15694/report.json)
· [Latest build smoke](../../../../harness/oddysee-gameplay/runs/ae-ordinary-start-cdd385a2/report.json)

The frozen Windows Debug executable under `build/verified-m2-h4` is built
from `af014a6fe` with the checked replay, route and armed-mine changes.
Its SHA-256 is
`dd1f2e24dfe2cb5cd877dc7bcc0a9933d235647986f89624104bf8ce5d44a30a`.
The [both-profile launch and restore check](../../../../harness/oddysee-gameplay/runs/d8f4e6242db04062bfc74004ed150b88/report.json)
passed on that exact executable. This is one case in integrated verification.

## Campaign execution

The [20-case campaign journal](../../../../harness/oddysee-gameplay/runs/milestone-2-integrated-dd1f2e24/state.json)
recorded seven passes, two case timeouts, eleven blocked cases and zero
inconclusive or unrun cases. Its source-input diff SHA-256 was
`375570a25c7805c87e459728e1f7619ea9c57c784119cfec641eebd642f2202a`.
The two ordinary route attempts reached the mine room. Their 200-second
case allowance included staging and overlapped simulation, and their normal
playbacks missed the deadline. Retain those attempts and rerun the cases
with one worker and longer deadlines.

The [single-worker follow-up](../../../../harness/oddysee-gameplay/runs/milestone-2-ordinary-follow-up-dd1f2e24/state.json)
passed both previously timed-out cases on the same executable. Each profile's
capture and three playbacks matched through step 1980. Vanilla took 68.047
seconds at 30 FPS and 3.335 seconds uncapped. All-mods took 68.148 and 3.252
seconds. The follow-up counted 11,880 successful playback steps and zero
model calls. Across the original queue and retries, all nine runnable cases
passed. The eleven explicit coverage gaps remain visible in the original
journal, including the Slig case checked separately below.

The read-only [Slig damage and cleanup check](../../../../harness/oddysee-gameplay/paramonia_mine_objects.py)
subsequently passed on the campaign's armed-mine recording, covering that
explicit gap against the same executable. The [pause tracker comparison](../../../../harness/oddysee-gameplay/evidence/rupture-farms/pause-profiles.md)
also passed on this build in both profiles.

## Recorder follow-up

The next Windows Debug executable was built from the same base
`af014a6fe740cd653db760709061240d7cbec4c4`, with tracked engine diff
SHA-256 `49e237551fcd74e22085386781d30e3ebbc085b3717bbbebeddd617c5f0308a0`.
The executable SHA-256 was
`cdd385a202f80dabbcf64893c311aa2ecff606239666ca11dba151ac8a67b5d3`.
The matching SDL3.dll SHA-256 was
`9fa7bcb4c3667bfe4cf5e5b740a1da708151af0d499c2d0afee50c9874ba181c`.
All 153 enabled engine tests passed. Two pre-existing tests were disabled.

The six-case follow-up recorded five passes and one failure. Both profiles
captured the extended ordinary route from Begin through the mine gap to the
electric gate, and both passed the Stockyard rock object checks. The
all-mods Paramonia capture again restored the armed mine and passed the
Slig damage and cleanup checks. These five follow-up cases were captures.
[Campaign journal](../../../../harness/oddysee-gameplay/runs/milestone-2-recorder-follow-up-cdd385a2/state.json)
· [Paramonia score](../../../../harness/oddysee-gameplay/runs/milestone-2-recorder-follow-up-cdd385a2/attempts/armed-mine-all-mods/1/object-score.json)
· [Stockyard evidence](../../../../harness/oddysee-gameplay/evidence/stockyard/rock-sack-replay.md)

The failed named-restore check timed out behind a resource error before
reporting the first launch. The missing menu animation existed in the
staged conversion. Its absolute JSON path measured 260 characters.
The supervisor now allocates shorter runtime paths and keeps descriptive
case IDs in the evidence directories.
[First attempt log](../../../../harness/oddysee-gameplay/runs/milestone-2-recorder-follow-up-cdd385a2/attempts/both-profiles-named-restore/1/failed-game.log)

On the same executable, the shortened path measured 219 characters. Both
profiles launched concurrently, restored the same named save at 2016/20/6
and kept all five profile settings. Across the six-case follow-up and this
retry, all six runnable cases passed with zero model calls. The two
journals preserve the original failure and the successful retry.
[Named-restore retry](../../../../harness/oddysee-gameplay/runs/milestone-2-compact-stage-cdd385a2/state.json)
