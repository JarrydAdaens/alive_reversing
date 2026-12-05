---
name: milestone-2
description: Deliver an owner-invoked gameplay testing and repair harness for Abe's Oddysee.
metadata:
  owner: "Jarryd Adaens"
  repo: "alive_reversing"
---

# Milestone 2 — Oddysee gameplay testing harness

After a play session or code change, the owner can start a finite Windows campaign against the original Oddysee data. It exercises the game, preserves failures, verifies repairs and continues testing other levels after a blocker. On completion the owner can see which build passed which checks and inspect each fix alongside its level evidence. This milestone owns story status. The [3 December design brief](../dictations-tier-0/2026-12-03_oddworld-testing-harness.md) supplies the detailed contracts and the original H0–H6 identifiers.

## Story index

| Story | Delivery responsibility | Depends on | Status |
| --- | --- | --- | --- |
| [H0 — Record and replay controller gameplay](#h0-input-recording) | Player recorder, playback and UI | Existing H2 replay work | [Partial](../implementation-plans/milestone-2/controller-recording/plan.md#verification) |
| [H1 — Verify one genuine defect](#h1) | Fixture, repair and evidence | Completed profile verification | [Done](../_boss-runs/milestone-2-gameplay-harness/h1.json) |
| [H2 — Record and replay a segment](#h2) | Input and native recorder | Completed profile verification | [Done](../_boss-runs/milestone-2-gameplay-harness/h2.json) |
| [H3 — Build the route corpus](#h3) | Route authoring | H2 for existing playback, H0 for owner recordings | [Partial](../implementation-plans/milestone-2/route-corpus/plan.md) |
| [H4 — Cover objects, saves and mods](#h4) | Fixture and coverage inventory | H1 for verified fixture workflow, H2 for replay checks | [Partial](../implementation-plans/milestone-2/fixture-coverage/plan.md) |
| [H5 — Run an unattended campaign](#h5) | External supervisor and integration | H1 and H2 | [Partial](../implementation-plans/milestone-2/campaign-supervisor/plan.md) |
| [H6 — Verify the integrated build](#h6) | Campaign integrator | H3, H4 and H5 | [Partial](../implementation-plans/milestone-2/integrated-verification/plan.md) |

## Starting evidence

The playable `jarryd/main` tree inspected on 3 December was `78d34dee3`. Its branch workflow identifies `jarryd/pre-beta-main` as the archive. Use the playable tree's build instructions and recheck the revision and local changes at campaign start.

| Reuse candidate on the playable branch | Questions at the start of the original harness work |
| --- | --- |
| `Scripts/StagePlaytest.ps1` stages stock assets in a fresh directory. `Source/AliveLibAO/ModPreferences.hpp` declares Sacred Stone checkpoints, speech command hints, rescue tracking and controller rumble. | Prove effective settings and save isolation in two running instances. Check how QuikSave is controlled separately from those four preferences. |
| `Scripts/RunPlaybacks.py` looks for a local `full.ao` and starts accelerated playback. `Source/AliveLibAO/GameAutoPlayer.cpp` records object state. | Locate a usable recording and measure what input, menu, clock and state boundaries it covers. The filename alone does not establish full-game coverage. |
| The playable branch's Milestone 1 QuikSave plan records staged lift and visibility reproductions and a Stockyard rock-sack diagnostic. | Recover their start recipes, verify them on the selected build and determine which can run unattended. |

## Stories

<a id="h0-input-recording"></a>

### H0 — Record and replay controller gameplay

Capture normal Oddysee play for future fixtures and routes. The recorder accepts only controller gameplay actions, with a persistent enable/disable option in Mods. Opening the pause menu suspends the recording and shows a 1990s-style `REC` indicator with a flashing red dot and a paused state. Unpausing resumes the recording. The recording and replay omit menu navigation.

**Acceptance.** Controller presses, holds and releases replay at the recorded simulation steps. Keyboard input, keyboard-derived gameplay actions and menu input never enter the recording or its playback path. Checkpoint and ending chunks are retained, death attempts are linked to recovery, and crashes retain recoverable input separately. An accepted player load, QuikLoad or quit discards only the active chunk. Verify the Mods setting, visible pause indicator and resume behavior on a rendered Oddysee build. See the [implementation plan](../implementation-plans/milestone-2/controller-recording/plan.md).

<a id="h0"></a>

### Completed prerequisite — Launch both profiles

The original campaign called this H0. Its [completed receipt](../_boss-runs/milestone-2-gameplay-harness/h0.json) and historical anchor are retained for existing evidence links.

Map the playable fork's staging, settings, fixture entry points, recorder, input consumption and update loop. Locate the retained saves and native recordings, and inspect the automation branch referenced in [Milestone 1](milestone-1.md#story-1) for reusable code. Record which facilities were exercised, which need extending, and where a new component belongs. The existing [harness directory](../../harness/README-HARNESS.md) documents agent verification modules.

**Acceptance.** Launch staged Oddysee twice with disposable saves and settings. Record the source revision, executable and dependency hashes, data identity and effective settings read back at runtime. In `vanilla` every gameplay mod is off. In `all-mods` every gameplay mod is on with its parameter values recorded. Verify a restore preserves the selected profile. Map QuikSave availability explicitly and use original checkpoints or replay prefixes for vanilla traversal.

<a id="h1"></a>

### H1 — Verify one genuine defect

Start with the reported timed bomb. Identify it by level, camera and trigger, then use a fixture and normal player input to capture the failing interaction. If already fixed, use a known failing revision for reproduction or choose another genuine defect for the first repair.

**Acceptance.** An external observer retains the trigger, last frames and crash or failed assertion. The same action fails before the fix and passes on the candidate, with evidence of continued play. One local defect-specific fix commit references the regression and matched evidence under the level and stable defect ID. Record build fingerprints, link the resulting commit from the campaign journal and preserve uncertain attempts. Leave a blocked sibling scenario in the queue and run another case successfully.

<a id="h2"></a>

### H2 — Record and replay a segment

[Implementation and verification](../implementation-plans/milestone-2/native-replay/plan.md)

Prove repeatability over multiple cameras, a death and retry, menu input and a restore. Use a monotonic replay step across pauses, loads and rewound game frames. Preserve held inputs, releases, simultaneous actions, start provenance and independently checked expectations.

**Acceptance.** Repeated native playback reaches the same meaningful checkpoints at normal and accelerated speed. A divergence identifies the first differing input or state. Demonstrate isolation from physical devices and other instances. Record which runs tested keyboard/controller mapping and which injected mapped actions. Established replays and assertions run locally with zero model calls.

<a id="h3"></a>

### H3 — Build the route corpus

Try existing executable recordings first. Test a short PlayStation/BizHawk input movie against native timing before investing in a full import. Where it diverges, retain the source and author a native route using guides, maps or timestamped video. Keep the source, route guide and versioned native recording traceable to each other.

**Acceptance.** Author the first synthetic playthrough using only audiovisual observations and ordinary player inputs. Replay it with read-only state checks. Cover ordinary completion, all rescues, maximum achievable casualties, speed-oriented play and a person's imperfect route with deaths and recoveries. Record starts, objectives, observed secrets, gaps and expected outcomes. Preserve the original run when adapting a route. Label downstream restarts as segment coverage.

<a id="h4"></a>

### H4 — Cover objects, saves and mods

Give each reachable screen and gameplay object type a coverage disposition. Track observed interactions separately from visits. Include secret areas, spawned objects and a scenario for each enabled mod. Verify its absence or disabled behaviour in vanilla.

**Acceptance.** Exercise bomb timing, damage and cleanup around Abe and a Slig, and rock pickup, consumption and projectile creation at the relevant events. In all-mods exercise the [QuikSave contract](milestone-1.md#story-1), including F5/F6, pause-menu actions, overwrite, death, checkpoints, named-save compatibility and repeat loads across cameras. Exercise moving objects and their relationships after restore. Independently validated starts allow testing to continue past a broken save. New mods enter the coverage inventory with a gap until a test uses them.

<a id="h5"></a>

### H5 — Run an unattended campaign

The owner can start, inspect, cancel and explicitly resume a campaign. An external supervisor persists a finite queue, scenario outcomes, crash and hang evidence, attempted repairs, resource limits and integrated commits. Isolate each worker's input, runtime data, build and repair worktree. One integrator preserves defect commits and reruns affected cases together.

**Acceptance.** Demonstrate a process crash, a blocked route and an interruption. Work continues on independent scenarios, then resumes from recorded progress without duplicating commits. Revisit a failure when there is new evidence or a distinct repair hypothesis. Stop on completion, cancellation, budget exhaustion or exhaustion of productive work. A later run requires explicit invocation. Measure replay throughput and model use separately.

<a id="h6"></a>

### H6 — Verify the integrated build

Run the required fixtures, corpus, rendered checks, normal input paths and feature cases in both effective profiles on one integrated revision and its identified build artifacts. Include applicable shared-engine and Exoddus smoke checks when shared behaviour changes. Record unavailable data as a verification gap.

**Acceptance.** The final status identifies the revision, fix commit range, evidence and counts for passed, failed, blocked, inconclusive and unrun cases. A green result requires every required case to pass for both profiles. Claim end-to-end completion only for a route from fresh game to ending, including any ordinary loads from that same traversal. Keep fixture starts, skipped sections and partial campaigns visible at their actual level of coverage.

## Delivery assumptions and next step

H0 is the next delivery for owner-authored gameplay recordings. Route sourcing and fixture inventory can continue independently. The full campaign needs the route corpus, fixture coverage and supervisor to converge before H6. Use separate implementation plans as each substantial story enters execution, with verification evidence in the plan and status here.

Size H0 after verifying the controller-only input boundary and the effect of pause on deterministic playback. Full-corpus effort depends on replay compatibility, route gaps and how many failures need investigation. Access to original game data, usable fixture starts and any historical failing build can add waiting time. Measure normal speed through the brief's 10× target and one through five concurrent instances on the actual host. Neither throughput nor a calendar completion date has been demonstrated.
