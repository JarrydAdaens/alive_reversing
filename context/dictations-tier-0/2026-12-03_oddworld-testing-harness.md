# Oddworld: Abe’s Oddysee — Autonomous testing harness

**Date:** 3 December 2026  
**Status:** Implementation design; the harness described here has not been built or verified.  
**Target:** The owner’s R.E.L.I.V.E. fork, using the original Oddysee game data on Windows.  
**Authority:** The owner’s decisions in the accompanying conversation. Supplied project documents provide architectural and workflow context; their implementation status must be checked against the current checkout.

## 1. Intended outcome

The owner explicitly starts a testing campaign after playing the game or changing it. The system exercises the game, discovers defects, reproduces and fixes as many as it can, verifies each fix, commits it, and continues. A blocker in one section must not prevent useful work elsewhere.

The desired morning result is a better game to play, a Git history explaining the fixes, and before-and-after evidence organised by level. A separate narrative bug report is not required. Unresolved work remains available for the next explicitly launched campaign.

The harness combines controlled fixtures with actual gameplay. Existing walkthroughs, input recordings and videos supply routes; the agent does not need to discover how to solve a decades-old game independently. Successful playthroughs become reusable regression assets so ordinary reruns can execute without model calls.

### Settled requirements

| Area | Required behaviour |
| --- | --- |
| Supported configurations | Exactly two: every gameplay mod disabled, and every gameplay mod enabled. Intermediate combinations are outside scope. |
| Fixture testing | Directly set up and stress gameplay objects, interactions, lifecycle transitions and relevant save/load behaviour. Reuse the fixtures the owner says already exist. |
| First synthetic playthrough | Play through normal player inputs using audiovisual observations. Guides and known routes are allowed; hidden gameplay state does not guide this player. |
| State-aware playthrough | Replay or play again through player inputs while inspecting engine state and checking invariants. |
| Route acquisition | Try existing executable input recordings first; otherwise reconstruct walkthroughs, maps and videos into native recordings. |
| Replay collection | Retain different play styles and outcomes, including speed, rescues, casualties, secrets, ordinary mistakes, deaths and recovery. |
| Execution | Support accelerated simulation and multiple isolated instances where the engine and host allow it. Ten times normal speed is a target to measure. |
| Repair provenance | One verified bug fix per commit, with reproduction, regression coverage where feasible, and before-and-after evidence. |
| Failure policy | Preserve the failure, work around the blockage to reach other tests, and revisit it when further progress is possible. A skipped test never passes. |
| Campaign lifecycle | Explicit invocation only. Finish and stop; do not schedule recurring runs or remain an active background tester. |
| Cost | Established replay and assertion checks run locally without LLM calls. Models are used for route creation, unfamiliar observations, investigation and repair. |
| Human involvement | Complete useful autonomous work first. Surface unresolved ambiguity or access problems when they genuinely prevent further progress. |

“Vanilla” means all gameplay mods are disabled in this fork. Core bug fixes remain present. It does not require reproducing historical crashes or corruption from the original executable.

## 2. Relationship to the existing project

### 2.1 What the supplied files establish

The supplied architecture places Oddysee gameplay in `Source/AliveLibAO/`, Exoddus gameplay in `Source/AliveLibAE/`, shared code in `Source/AliveLibCommon/`, and the standalone launcher in `Source/relive/Exe.cpp`. It describes a C++17/CMake/SDL3 build. These are starting points for implementation discovery, not a fresh audit of the current fork. [P4]

The QuikSave plan explicitly recommends reusing an existing recording/playback system when its timing and event coverage fit. The workflow also links an existing `harness/README-HARNESS.md`, whose purpose must be inspected before choosing a directory for this game-testing system. It may describe agent workflow modules rather than gameplay automation. [P1, P2]

Preserve the existing ownership of documentation: milestone files own story delivery status; implementation plans hold execution steps and verification evidence. This document defines the new harness. It does not mark existing milestones complete. [P2, P6]

### 2.2 Reconcile the historical snapshots

The attachments are not a synchronized repository snapshot:

- The older QuikSave plan inspected upstream `master` at `fe6f54c4b349f344fccd1bc0bf0839ee58db7e34` and described absent Oddysee live-object serialization. [P1]
- The milestone identifies a different, existing `beta` implementation at `155ae1d2637f21ae4762b012f6585acb4b962a41`, with F5/F6, live-object restoration and a recorded local playtest. It also points to a related automation branch. [P5]
- That milestone still says “Not started”, while the owner now describes a playable fork, toggleable mods, existing fixtures and many completed fixes.

Therefore inspect the current implementation before adding anything. Do not restart QuikSave from scratch or assume gameplay fixtures are absent. Use the current code to establish capabilities, and the owner’s requirements and maintained feature contracts to establish intended behaviour. An existing implementation can itself contain the bug being tested.

The actual repository checkout, project-root `AGENTS.md`, current mod registry, recorder implementation and current fixture APIs were not attached. Their discovery is implementation work, not a reason to reopen the settled product decisions.

### 2.3 Workspace and branch conventions

Follow the supplied branch roles: `master` mirrors upstream; `jarryd/develop` integrates topic work; `jarryd/main` receives verified work; `jarryd/<topic>` holds features and fixes. Begin harness work from the current integration branch and use isolated worktrees for repairs. Confirm actual remotes and branch tracking first. [P3]

Never overwrite the owner’s in-progress edits. If the requested feature exists only as uncommitted work, preserve it in an isolated campaign snapshot and record that identity. If its intended contents cannot be established, test the known revision and identify the untested change instead of silently omitting it.

Use staged game data, private settings and disposable saves. The historical install path in the plan is `D:\SteamLibrary\steamapps\common\Oddworld Abes Oddysee`; discover the actual location. Keep the original executable and personal saves usable. [P1]

The campaign’s normal output is local verified commits and integrated test results. Pushing, release publication and replacing the owner’s installed build follow the existing repository workflow and any explicit campaign authorization. They are not necessary to finish a testing campaign. The supplied workflow describes CI coverage for `master`, so verify actual CI coverage before relying on fork-branch results. [P3]

## 3. System structure

| Component | Responsibility |
| --- | --- |
| Campaign supervisor | Own the finite work queue, process lifecycle, budgets, checkpoints, failure deduplication, retries and final verification. Remain alive if a game instance crashes. |
| Game adapter | Launch the right game, apply a profile, deliver player inputs, control simulation pacing, capture output and expose permitted test operations. |
| Fixture runner | Arrange controlled states, execute actions, inspect outcomes and create minimal reproductions. |
| Replay runner and corpus | Store source material, route guides, native input recordings, expectations and starting-state recipes; replay them without live planning. |
| Observers | Check audiovisual expectations, process health and, in the state-aware mode, engine invariants. |
| Repair workers and integrator | Investigate failures in isolated worktrees, implement and verify fixes, create one commit per defect, then integrate and retest. |

Keep orchestration separate from the game process so a crash, modal error dialog or hung simulation cannot destroy the campaign queue. Reuse the fork’s tools and implementation languages where practical; this design does not require a new dashboard, service or agent framework.

### 3.1 Exactly two profiles

| Profile | Configuration | Coverage |
| --- | --- | --- |
| `vanilla` | All registered gameplay mods off. | Base-game fixtures and routes, original save/checkpoint behaviour, rendering and normal input. |
| `all-mods` | All registered gameplay mods on, with their effective parameter values recorded. | Applicable base-game regressions plus the actual behaviour introduced by every mod. |

Build the profiles from the real mod registry or settings implementation. Read back the effective configuration at startup and record it; do not inherit yesterday’s menu settings. Apply the same profile to every worker and restored state belonging to that run. A save must not silently re-enable a mod.

Harness controls such as frame stepping, telemetry and fixture setup are testing facilities, not gameplay mods. They may support either profile without granting the player mod-only abilities. In particular, vanilla traversal must not depend on enabling the player’s QuikSave feature.

Discover new mods when the registry changes. Add them to `all-mods` and identify their missing tests. No individual-mod or combination matrix is required. If all mods cannot actually coexist, that is a failure of the supported configuration.

### 3.2 Three testing modes

| Mode | Player/controller observations | Permitted game actions | Result proves |
| --- | --- | --- | --- |
| Fixture | Relevant internal state and rendered output. | Direct setup, object construction, stepping, failure injection and player actions. | The specific arranged interaction behaves correctly. |
| Black-box play | Screens, audio and normal player-visible feedback; external guides are allowed. | Ordinary keyboard/controller actions through the normal input path. | The tested route works from a player’s observable perspective. |
| White-box play | The same output plus read-only engine state and invariant results. | Ordinary player inputs; no state correction during scored traversal. | The route works while the specified internal conditions remain valid. |

Bootstrap the first synthetic gameplay route in black-box mode, then run it with internal observation. Instrumented fixtures can be developed alongside that work.

A supervisor can detect process exit, window loss or lack of progress, collect diagnostics after failure, and record profile/build metadata without giving hidden gameplay information to the black-box player. Hidden state must not secretly choose its movement, timing or route. White-box failures may pause a run for diagnosis, but must never be repaired by silently altering live counters or objects.

Direct setup or jumping beyond a blocker produces a fixture or resumed segment result. It does not count as uninterrupted gameplay through the skipped section.

## 4. Replay assets and acquisition

### 4.1 Keep three kinds of asset distinct

1. **Source material:** An original TAS movie, written guide, map, video or owner recording, with its provenance preserved.
2. **Route guide:** A sequence of locations, actions and objectives that an agent can interpret while creating or repairing a native recording.
3. **Native regression recording:** Executable inputs with a defined start, timing convention and independently justified expectations. A regression runner follows it exactly and reports divergence.

An agent may adapt a route during authoring or investigation. It must not silently replan during an exact regression run and then declare the original recording passed. Save adaptations as new versions with their source, parent and reason for change.

### 4.2 Acquisition order

**First, inspect existing native recordings and downloadable input movies.** Inventory the fork’s recorder and any automation assets in the project history. Investigate the automation branch identified in the supplied milestone before duplicating relevant work. Then examine existing TAS/input recordings. [P1, P5]

There are concrete public starting points. TASVideos provides a `.bk2` download for an all-99 rescue run, and a downloadable maximum-casualties submission. Both describe PlayStation/BizHawk recordings; neither has been demonstrated to run directly in this native fork. See the dated source register below. [W1, W3]

Importers must retain platform, game revision, emulator/core, initial state, controller configuration and source frame numbers. BK2 includes a per-frame input log plus replay metadata and synchronization settings; some movies also contain an emulator savestate. That state is not a native Oddysee checkpoint. [W4]

Try a short representative section before importing a whole campaign. Demonstrate how source input polling, loading and frames map to the native engine. Do not assume one emulator frame equals one simulation update. If literal playback cannot synchronize, use the movie as a route reference and record a validated native execution.

**Second, reconstruct written walkthroughs and maps.** Extract screen transitions, puzzles, secrets and objectives; execute them in the game; record the resulting inputs and verified checkpoints. Track gaps between the guide and actual level coverage.

**Third, reconstruct videos where useful.** Divide a video into level/camera segments with source timestamps. Infer action sequences, execute them, and refine timing from the actual game. Video alone does not reveal exact button presses or necessarily show uncut gameplay. Preserve visible mistakes, deaths and recovery as useful scenarios instead of automatically optimizing them away.

The owner’s own play sessions should also be recordable. They are a direct source of the play patterns already uncovering defects.

### 4.3 Initial corpus

The owner suggested roughly five distinct playthroughs as a useful collection, not a permanent limit or a substitute for coverage.

| Route family | Purpose |
| --- | --- |
| Ordinary completion | A complete route using normal sneaking, running, jumping, puzzles and transitions, without depending on known corruption. |
| Rescue/good ending | Rescue every available Mudokon and verify the intended ending and progress counters. |
| Casualties/bad ending | Exercise intentional casualties, loss counters and the bad-ending route. Establish the achievable target from the game; do not assume a source titled “maximum casualties” means every Mudokon can be killed. |
| Speed-oriented | Exercise demanding timing and unusual action sequences, with any exploit dependencies explicitly identified. |
| Recorded imperfect play | Reproduce a chosen person’s route, including meaningful deaths, retries, reversals and mistakes. |

Supplement these with segments for missed secrets, screens, object interactions and mods. A speedrun that skips an area does not cover it. An all-rescue label does not establish every-screen or every-item coverage.

Source recordings are evidence of what happened in that source environment, not unconditional definitions of correct behaviour. For example, the author notes for the rescue TAS explicitly describe sprite corruption and an invisible-Abe exploit. The harness must not reintroduce such corruption merely to keep that movie synchronized. Use an ordinary route for baseline correctness and preserve the exploit sequence as a robustness test where useful. [W2]

### 4.4 Recording contract

| Field group | Minimum contents |
| --- | --- |
| Identity | Stable scenario ID, version, parent recording and content hash. |
| Source | Author/source URL or local origin, source timestamps or frames, platform and adaptation notes. |
| Applicability | Supported profiles, relevant mod contract, input backend and format version. |
| Build/content | Recording build identity, game-data hashes, relevant dependency versions and compatibility findings. |
| Start | Fresh-game recipe or a versioned checkpoint/fixture with provenance; RNG initialization where relevant. |
| Inputs | Ordered press/release/held states and required axes or menu events against the declared replay clock. |
| Expectations | Named checkpoints, visible outcomes, permitted intentional deaths, state assertions where applicable, and ending/progress objectives. |
| Coverage | Level/path/camera IDs, interactions actually observed, secrets, feature use and known gaps. |
| Segmentation | Segment boundaries, dependencies and independently reproducible restart recipes. |

Recording-build identity is provenance, not a rule that rejects every future revision. Compatibility must distinguish a changed build awaiting verification from an incompatible content, snapshot or input format. The purpose of the corpus is to test changes.

## 5. Deterministic execution, input and speed

### 5.1 Establish repeatability before depending on it

Run the same short recording repeatedly from the same start and compare meaningful milestones. Inspect randomness, simulation clocks, asynchronous loading, event ordering, object updates and configuration until any divergence is explained.

Use frame-indexed input at a defined consumption boundary, not delays measured in wall-clock milliseconds. Preserve held states, releases, simultaneous buttons and ordering. The recorder must cover menus and pauses as well as movement.

Give the harness a monotonic replay step independent of the game’s saved frame counter. QuikLoad may rewind the latter; paused or loading states may stop normal gameplay updates. Record the mapping between replay steps, simulation updates and restore epochs so inputs are neither repeated nor lost across those boundaries.

Normalize only incidental data when comparing state, such as addresses or unstable allocation identifiers. Preserve gameplay-relevant positions, timers, references, inventory and object states. A hash mismatch should lead to a useful state difference, not an unexplained failure code. Read-only observers must not change simulation behaviour.

### 5.2 Input fidelity and host interference

The first synthetic playthrough must exercise normal player controls. Synthetic keyboard/controller events should enter the same mapping and gameplay path as real input. If fast replays inject a lower-level action stream, record that distinction and retain actual synthetic keyboard/controller checks for the bypassed layers.

Do not claim an action-bit replay tested OS focus, key mapping, device selection or platform event handling. Conversely, do not rely on one global desktop keyboard stream to control several parallel windows independently.

Each instance needs a private input channel, save/configuration directory, output directory and process identity. Use per-process input adapters for parallel native playback, or separate desktop/session environments when actual OS input requires focus. Prove that one worker cannot type into another.

Physical controllers and incidental keyboard activity must not contaminate deterministic runs. Isolate or ignore those devices for the test instance and record that policy. Multiple-controller or focus problems should produce a targeted reproduction when relevant; they should not stop unrelated fixture and replay work. Release held inputs and clean up worker processes on cancellation or crash.

### 5.3 Acceleration and rendering

Increase throughput by removing pacing and executing more unchanged simulation steps. Do not multiply physics time or skip gameplay updates. Validate equivalent milestone outcomes at normal and accelerated speed before trusting the acceleration path.

Ten times speed and five concurrent playthroughs are useful goals, not established performance facts. Measure effective simulation speed and host resource limits. Loading, rendering and process contention may constrain throughput.

Use headless execution for checks it can actually establish. Visual defects require rendered output; audible behaviour requires suitable audio capture. A headless pass cannot certify either. Keep rendered coverage in both profiles, capture meaningful checkpoints and recent-frame buffers, and reproduce relevant failures at normal speed when presentation or timing could matter.

Use simulation-based deadlines for expected gameplay progress and wall-clock watchdogs for a process that stops advancing. Declare these bounds in the scenario or campaign settings. Normal cutscenes, pauses and intentional deaths must not automatically become hangs.

## 6. Fixtures and coverage

### 6.1 Build an inventory from the actual game

Combine reachable level/path/camera data, object factories, dynamic spawners, existing fixtures and observed routes. Give every reachable screen and gameplay object type a recorded coverage disposition. Identify secret areas and mod-added content explicitly. Do not equate a compiled class list with everything the player can encounter.

Track screen visitation separately from interaction coverage. Walking past a bomb does not test triggering it; completing a level does not demonstrate its inventory, death or restoration behaviour. Authored but unreachable content can be excluded with a reason, rather than inflating or silently shrinking the denominator.

Prioritize objects already implicated in failures, boundary states and interactions with shared systems. Expand combinations according to plausible failure mechanisms and discovered gaps. The goal is broad, observable gameplay coverage, not an impossible claim to enumerate every combination of game state.

### 6.2 First vertical example: the reported timed bomb

Resolve the actual object type from the owner’s flask/liquid description and failing location. Do not guess its class name. Use it to prove the complete discovery-to-commit workflow.

| Fixture | Relevant checks |
| --- | --- |
| Abe beside the bomb; trigger it | Trigger, timer and explosion progress correctly; Abe follows the expected damage/death behaviour; the game remains valid. |
| Slig near the bomb | Enemy reactions, damage and destruction remain valid; no invalid object references survive cleanup. |
| Other applicable objects nearby | Exercise relevant blast interactions, chained events and object removal with explicit expected outcomes. |
| Timer boundaries | Trigger and observe before, during and after expiration, including simultaneous collision/destruction events. |
| Camera/lifecycle boundaries | Exercise supported offscreen, camera-change and removal behaviour while the object is active. |
| Repetition | Repeat creation, triggering and cleanup; inspect duplication, stale references and resource accumulation. |
| QuikSave/QuikLoad in `all-mods` | Restore supported ticking/exploding states and compare continuation with the expected saved state. |

Use production object construction and update paths as far as possible. A mock that avoids the crash-producing code is not sufficient. If the reported bug is already fixed, use its historical failing revision when available, or exercise the workflow with another reproducible defect; do not invent failure evidence.

### 6.3 Inventory and other state assertions

The rock example needs event-level checks: collecting a known quantity applies the expected inventory change; a completed throw consumes the expected amount and creates the intended projectile. Check these before the count reaches an obviously invalid value.

Set assertions at valid lifecycle boundaries and account for legitimate intermediate animations, dispensers, scripted spawns and cleanup. A naive count across every object at every frame can be wrong even when the game is correct.

Extend justified checks to rescue/loss counters, switches, control targets, possession, platform attachment, object ownership, timers, resources and transition completion. Preserve the violating state; the observer must not clamp a negative count or repair a missing reference.

### 6.4 Existing QuikSave requirements

Use the current feature contract and the supplied milestone’s acceptance criteria to create `all-mods` scenarios. The supplied requirements include F5/F6 and pause-menu paths, slot overwrite, midair restore, death recovery, checkpoint replacement, trapped-state recovery, named-save compatibility and appropriate shared-engine regression. The milestone also documents beta behaviour that differs from those requirements; that beta behaviour is not automatically the desired contract. [P1, P5]

Include representative moving platforms, enemies, live items, possession, Elum, Mudokons, switches and same-camera/cross-camera restoration. Exercise invalid restoration and repeated loading where relevant. Keep the original named-save compatibility fixtures distinct from harness checkpoints. [P1]

Harness recovery must not depend solely on the QuikSave code being tested. Retain deterministic replay prefixes, native checkpoint recipes or independently validated setup paths. If a snapshot becomes incompatible after a code change, rebuild the starting state instead of misclassifying incompatible serialization as a gameplay regression.

### 6.5 New mods must actually be exercised

Existing playthroughs demonstrate regression coverage only for what they touch. Adding a motorbike requires tests that mount, ride, collide, transition, dismount and, where supported, save/load it. Passing five old routes that never use it does not establish the feature works.

Run new-feature scenarios with `all-mods`, and verify that `vanilla` still excludes the feature. The same rule applies to a Mudokon-slapping feature or any future addition. No intermediate mod profile is needed.

## 7. Recognising failures without accepting bad behaviour

| Failure class | Detection and useful evidence |
| --- | --- |
| Crash | Supervisor observes termination or a crash dialog; retain the triggering inputs, last rendered frames, logs and a dump/stack when available. |
| Hang or stalled progress | Separate an unresponsive process from a live game that cannot reach its next expected checkpoint; retain observed progress over a bounded interval. |
| Visual defect | Check scenario-specific visible requirements and image differences at meaningful checkpoints; retain matched frames or a short sequence. |
| State defect | Preserve the failed invariant, relevant before/after values, event sequence and object identities. |
| Replay divergence | Record the earliest mismatch and determine whether it is a game regression, input desynchronization, content mismatch, intended feature change or harness defect. |
| Environment defect | Isolate launch, permissions, input-device, window, dependency or resource problems from game logic, then continue work that remains possible. |

“Abe is missing” is a failure when the scenario requires him to be visible, not during every transition, death or legitimate occlusion. Expected deaths in an imperfect playthrough should be verified as part of the route; unexpected deaths are deviations.

Establish expectations from the maintained feature contract, independently checked gameplay, reference material and explicit invariants. A recording made on the current build is not automatically a correct visual baseline. Validate important checkpoints during corpus authoring.

Routine local checks can compare established images, visible landmarks and assertions without model calls. Use narrow, justified tolerances for presentation variation; broad masking must not hide gameplay defects. Model-assisted visual inspection remains useful during initial play and unfamiliar divergence. No claim is made that deterministic checks detect every previously unknown visual problem.

A repair worker must not obtain a pass by deleting assertions, broadening tolerances to include the bug, accepting a broken image as the new baseline, bypassing the failing action or changing the profile. If an intended feature change invalidates a route, create a new recording and expectation version with its rationale. Preserve the original failure and source recording.

## 8. Autonomous campaign lifecycle

### 8.1 Start and preflight

An explicit campaign request authorizes the configured test, diagnose, repair, verify and local-commit workflow. The launcher should support starting, inspecting progress, cancelling and explicitly resuming a campaign. Final command names and integration into existing tooling are implementation choices.

Capture the starting revision, working-tree snapshot if needed, executable/dependency hashes, game-data identity, two profiles, corpus version, selected scope and resource settings. Verify launch and isolation. Build the queue from fixtures, recordings, known unresolved failures and coverage gaps.

Begin baseline work with `vanilla`, then `all-mods`. A vanilla blocker must not prevent independent all-mods diagnostics or other levels from being tested; it simply prevents a complete baseline pass. Do not fix a vanilla failure by enabling a mod.

Use existing campaign defaults so the owner does not have to answer configuration questions each night. Support time, token and worker limits without assuming a 45-minute deadline. Record model use separately from local replay throughput.

### 8.2 Discover, repair and continue

1. Run queued scenarios against immutable build artifacts.
2. On a new failure, preserve the reproduction context and evidence before restarting or changing code.
3. Deduplicate known signatures while retaining every affected scenario and profile.
4. Reproduce the failing action and reduce it to a fixture or short replay where feasible.
5. Diagnose and patch in an isolated repair worktree.
6. Demonstrate the reproduction fails on the pre-fix build and passes on the candidate. For nondeterministic failures, retain the seeds, attempts and remaining uncertainty rather than claiming a single clean run proves resolution.
7. Run targeted related checks, including the other supported profile where the fix could affect it. Capture suitable after evidence.
8. Commit the verified fix, its regression coverage and evidence references as one defect-specific change.
9. Integrate verified fixes in order, revalidate affected scenarios on the integrated revision, and resume useful work.

If reproduction or repair remains blocked, persist what was attempted and move on. Recover downstream testing through a known-good segment start, replay prefix or explicitly labelled fixture. Do not erase the blocked traversal or mark it complete.

After a pass, revisit unresolved failures when a new fix, new evidence or distinct hypothesis makes progress plausible. Repeatedly rerunning an unchanged failing test or asking a model to repeat the same unsuccessful patch is not progress. Preserve the next useful investigation for a future campaign when current options are exhausted.

### 8.3 Parallel work and integration

Each worker needs its own worktree, build output and runtime directories. Never rebuild the executable another worker is testing. Workers can investigate independently, but one integrator should serialize changes onto the campaign branch and rerun affected checks after integration.

Keep the defect commits intact when integrating; unrelated fixes must not be squashed into one provenance entry. If two symptoms share one root cause, one fix can reference both reproductions. Harness infrastructure work belongs in separate descriptive commits.

Tests passing on separate worker branches do not establish that their combined revision passes. Final stability is evaluated on one recorded integrated revision and its exact built artifacts.

### 8.4 Durable state and stopping

Persist the queue, run identities, evidence references, failure signatures, attempted fixes and completed segments as work proceeds. On interruption, completed evidence remains usable and unfinished work is recoverable. Reconcile any existing fix commit before retrying so a restart cannot create duplicate commits.

A campaign stops when its work is complete, its configured resource allowance is exhausted, or remaining items have no productive autonomous next step. It also stops on explicit cancellation. It does not launch tomorrow’s campaign automatically. After a restart, an explicit resume continues the saved campaign.

| Scenario state | Meaning |
| --- | --- |
| Passed | All declared checks for this scenario completed on the recorded revision/profile. |
| Failed | A check or expected outcome was violated. |
| Blocked | A prerequisite or earlier failure prevented the intended execution. |
| Inconclusive | Execution or evidence cannot establish the result, including an unresolved flaky reproduction. |
| Not run | No result exists for this campaign/revision. |

A recorded workaround does not change a blocked result into a pass. Distinguish completed segments from a continuous fresh-game-to-ending playthrough.

The campaign itself can finish useful work with unresolved defects. The final short status should identify the tested revision, fix commit range, pass/fail/blocked counts and any issue that actually needs the owner. The detailed provenance remains in Git and the evidence folders; no separate narrative report or per-bug notification is required.

## 9. Evidence and commit provenance

### 9.1 Level-based evidence folders

Use a game-QA directory selected after inspecting the existing repository. The following paths are proposed conventions, not claims about existing files:

| Example path | Contents |
| --- | --- |
| `qa/evidence/Paramonia/BUG-000042/before/game.png` | The relevant failing game frame. |
| `qa/evidence/Paramonia/BUG-000042/before/desktop.png` | A full-desktop capture when the crash dialog or host-level symptom is the evidence. |
| `qa/evidence/Paramonia/BUG-000042/after/game.png` | The corresponding working state after the same triggering sequence. |
| `qa/evidence/Paramonia/BUG-000042/evidence.json` | Reproduction, profile, build identities, expected/observed results and artifact references. |
| `qa/evidence/Paramonia/BUG-000042/before/trace.json` | Failed state or event sequence when a screenshot cannot establish the defect. |
| `qa/evidence/Paramonia/BUG-000042/after/trace.json` | Passing assertion and continuation evidence for the same case. |
| `qa/evidence/System/BUG-000043/` | A defect with no meaningful level, such as input initialization. |

Use the real level’s display name, normalized for the filesystem, and retain canonical level/path/camera IDs in metadata. Cross-level defects may have several level entries linked to one defect ID. Allocate IDs centrally so parallel workers cannot collide.

Keep raw captures. An annotation may explain a frame but must not replace or alter the underlying proof. Retain a rolling pre-failure frame/input buffer so a crash does not leave only an empty desktop.

### 9.2 What counts as before and after

| Defect | Before | After |
| --- | --- | --- |
| Missing or incorrect sprite | Matched screenshot/sequence at the failing visible checkpoint. | The same checkpoint with the expected rendering. |
| Bomb crash | Trigger sequence, last frames, crash evidence and diagnostics. | The same bomb interaction completes, relevant checks pass, and gameplay continues. |
| Wrong inventory | Input/event trace and failed inventory/projectile assertion. | The same sequence with correct values and passing assertions. |
| Hang | Evidence of stalled updates or missing progress over the declared interval. | Progress through that interval and the required next checkpoint. |
| Duplicate/stale objects after load | Object/state evidence and a visible symptom where available. | Corresponding state and repeated continuation without duplication or invalid links. |

A healthy screenshot from another room is not proof that the original failure was fixed. Absence and timing claims need observations over an appropriate interval, a trace or a meaningful assertion; a single screenshot may be insufficient.

### 9.3 One verified bug, one commit

Each fix commit should explain the symptom, cause, change and validation, and reference the stable defect ID and level. Include the regression fixture/replay where practical and stable paths to before/after evidence.

Keep lightweight evidence such as screenshots and manifests with the project according to its artifact policy. Large clips/dumps may use an existing durable artifact location, but references must remain resolvable and include hashes. Do not rely solely on temporary worker directories. Game-data identity belongs in manifests; private game assets need not be copied into Git.

Record the pre-fix revision and tested candidate tree/build fingerprints inside committed evidence. Associate the resulting commit ID in the campaign journal after committing; a commit cannot embed its own final hash in an unchanged committed file.

Unresolved defects remain in the machine-readable queue with their evidence and attempted approaches. Do not create a “fixed” commit for an unverified patch. A useful partial campaign may legitimately leave failures and uncommitted investigation branches for later work.

## 10. Final verification and honest coverage

After integration, run the required corpus and fixtures against the final revision in both supported profiles. Include rendered checks, input-path coverage and feature-specific scenarios. If the final verification cannot finish, retain that incomplete state rather than combining results from earlier revisions into a pass.

Keep these claims separate:

- **Scenario pass:** Its declared actions and assertions passed.
- **Segment coverage:** A particular area was exercised, possibly from a checkpoint or fixture.
- **End-to-end completion:** A fresh-game route reached its ending without harness warps or skipped sections; intentional gameplay deaths and ordinary permitted loads remain part of the route. Loaded saves must have been created during that route or retained from a validated interrupted continuation of it. Loading a prebuilt downstream save counts as segment coverage even through the ordinary game UI.
- **Campaign coverage:** The required screen, object, interaction and feature inventory has recorded dispositions for this revision.

A green release gate means the agreed required suite passed for both profiles on the final revision, with no hidden blocked or inconclusive requirements. It is evidence for that suite, not a mathematical guarantee that every possible game state is bug-free.

For shared-platform or Exoddus-facing changes, perform the relevant shared-engine and Exoddus smoke checks described by the existing project when the needed data is available. If unavailable, record the verification gap and continue independent Oddysee work. This does not add a third mod configuration. [P1, P5]

## 11. Implementation milestones

Register these in the project’s existing milestone system after checking its current numbering. Use separate implementation plans for substantial work and leave unrelated story status alone. [P2, P6]

| Stage | Work | Acceptance |
| --- | --- | --- |
| H0 — Inspect and reuse | Locate the current checkout, project instructions, mod settings, fixtures, recorder, frame/input boundaries, build commands and relevant automation work. | A source-backed capability map identifies what exists, what will be extended and what must be built. A staged game launches under both effective profiles. |
| H1 — Prove one defect workflow | Use the reported bomb or another genuine reproduced defect to join fixture setup, synthetic input, external crash detection, repair and evidence collection. | A failing pre-fix reproduction and passing candidate produce one verified fix commit with level-organised evidence. An unfixable sibling scenario is retained while another test continues. |
| H2 — Record and replay reliably | Extend/reuse native recording; define clocks, input fidelity, snapshots, checkpoints and expectations. | A representative multi-camera segment, including death/retry and relevant menu actions, repeats reliably. Normal and accelerated execution agree on meaningful results. Input contamination is detected or isolated. |
| H3 — Establish the route corpus | Validate a short TAS import/adaptation, then use guides/videos to build the required route families and fill coverage gaps. | The first visual-only synthetic route is recorded; it can subsequently run with state observation. Source lineage, intentional mistakes and incomplete sections are explicit. Whole-game route creation proceeds despite isolated blockers. |
| H4 — Expand fixtures and both profiles | Cover gameplay types, risky interactions, state invariants, QuikSave contracts and all enabled features. | Coverage inventory identifies tested and missing cases. The bomb and rock examples are represented. New mods cannot be declared tested without exercising them. |
| H5 — Run unattended campaigns | Add isolated parallel workers, repair integration, durable queue state, bounded retries, cancellation and explicit resume. | A campaign survives a game crash, continues beyond a blocked section, retains partial progress across interruption and stops without scheduling another run. Established regression runs make no model calls. |
| H6 — Verify the integrated result | Run complete required routes and checks against one final build in both profiles. Measure throughput and retain exact result provenance. | Required checks pass or remaining failures/gaps are honestly retained. Every claimed fix has its commit and evidence; end-to-end claims contain no harness skips. |

Do not wait for a complete campaign recorder before gaining value from fixtures. Do not wait for every fixture before attempting guided play. The first useful delivery is one real defect handled end to end; coverage and autonomy grow from that functioning path.

## 12. Source register

### Supplied project context

These are the original uploaded filenames. They were reviewed for this design on **3 December 2026**; no live fork checkout was supplied or audited.

| ID | File | Relevant context |
| --- | --- | --- |
| P1 | `oddworld-oddysee-quiksave-plan.md` | Historical upstream findings, staged Windows setup, source pin, save/lifecycle requirements, replay reuse, compatibility and verification matrix. Its execution record is dated 26 November 2026. |
| P2 | `agenticworkflow.md` | Context routing, milestone/implementation-plan ownership and the existing harness-module reference. |
| P3 | `branch-workflow.md` | Upstream/fork roles, topic/integration/trunk conventions, local verification and publishing rules. |
| P4 | `design.md` | Engine layout, build architecture and project purpose. |
| P5 | `milestone-1.md` | Existing beta QuikSave findings, automation-branch lead, feature acceptance and historical story status. |
| P6 | `README-MILESTONES.md` | Milestone organization and status ownership. |

### Public replay sources

Pages were checked on **3 December 2026**. Replay files were not downloaded or executed, so these are acquisition leads, not validated native test assets.

| ID | Source and date | What was established |
| --- | --- | --- |
| W1 | [TASVideos movie 7048 — Samtastic’s 100% run](https://tasvideos.org/7048M), published **6 April 2026**. | All 99 rescues/good ending; PlayStation USA v1.0; BizHawk 2.11; an emulator replay download explicitly labelled `.bk2`. |
| W2 | [TASVideos submission 10230 — author notes](https://tasvideos.org/10230S), submitted **26 February 2026**, last edited **9 April 2026**. | Power-on start and Octoshock metadata; intentional deaths, major skips, RNG manipulation and sprite-corruption/invisibility exploits. |
| W3 | [TASVideos submission 10130 — maximum casualties](https://tasvideos.org/10130S), submitted **1 January 2026**, last edited **12 January 2026**. | PlayStation USA v1.0, BizHawk 2.11, power-on start, a download link and a stated very-bad-ending objective. Exact native casualty targets remain to be established. |
| W4 | [BizHawk BK2 format documentation](https://tasvideos.org/Bizhawk/BK2Format), last edited **19 October 2023**. | Archive structure, input log, header metadata, synchronization settings and optional emulator state. |

No engine-native full-game recording was verified during this targeted source check. Its availability remains an implementation discovery task.
