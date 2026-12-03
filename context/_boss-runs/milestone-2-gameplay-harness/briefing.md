# Milestone 2 gameplay harness execution

[Milestone 2](../../milestones/milestone-2.md) owns status for H0–H6. The source is the [3 December brief](../../dictations-tier-0/2026-12-03_oddworld-testing-harness.md). The run starts at `acdcf77de` on `jarryd/main` in the active linked worktree. The untracked playtest handover and reference image predate this run and are outside its change set.

Use one implementation worker at a time. Each verified story gets one local commit using the commit-log skill. Only the coordinator changes milestone status and commits. Keep stock data, personal saves and runtime output outside Git. Document missing runtime evidence, defer user questions to the final handoff, and continue independent work. No remote publication is requested.

## H0 dispatch

The staging worker owns `harness/oddysee-gameplay/`, the harness index and runtime configuration/readback in `Source/relive/Exe.cpp`, `Source/relive_lib/` and `Source/AliveLibAO/` as needed. Verify two isolated profiles, their actual settings and restore behavior. Reuse native recording/staging and record unresolved automation or fixture leads in the module or implementation plan. Commit and status are coordinator-owned.

Model and effort requested: inherit. Observed worker model and usage: unavailable from spawn response. Delivery receipts are stored beside this briefing when a story has passed its checks.

## Inputs checked during H0

- The pinned upstream automation revision `4da137865efc30af780fb42e1de8d38a2543a8b6` contains the [bot run scripts](https://github.com/MrSapps/alive_reversing/blob/4da137865efc30af780fb42e1de8d38a2543a8b6/Source/Tools/bot_runs/README.md), including replay from a recorded input stream. Its published Oddysee example stalls near the start; its longer runs are Exoddus. The bot observes gameplay state and supports rewinds; the initial Oddysee black-box proof has to use player-visible observations.
- TASVideos downloads are under the active worktree's ignored `build/oddworld-harness-source` directory. Nested BK2 SHA-256 for [7048M](https://tasvideos.org/7048M) is `ba3c40c7e812d8a3948e02e1befb341583649cb3f8af19883bc50e43a49051fb` (Octoshock). The corresponding hash for [10130S](https://tasvideos.org/10130S) is `5f4190440c30007d7373c10df0105a0e4d0beed6efafdb254b7f22047c334381` (Nymashock). Both identify PlayStation USA v1.0. Their first non-neutral frame is 957 and 992 respectively (zero-based), and their controller columns differ. Neither has been executed here yet.
- An authored 90-tick mine is present in converted Paramonia path 1, TLV `{010303F0-00000000-00000000-00000000}`. The actual location of the owner's reported crash is unknown. A separate candidate for H1 is an active mine losing its timer across QuikLoad. `TimedMine` lacks a save-state override and the existing AO dispatch for the shared runtime type handles `MovingBomb`. Reproduce before changing anything.

## H1 dispatch

H0 reconciled at `8681b6d48`. The defect worker owns the local discarded-when-unused fixture adapter, required engine seams, a focused game fix if reproduced, and level-specific evidence. Start from the H0 build. Reproduce an authentic failure with ordinary player inputs after fixture setup. Preserve the failing run before patching. Verify matching after evidence on the candidate and continue past a blocked sibling case. The coordinator owns Milestone 2 status and the authorized local commit.

Model and effort requested: inherit. Observed worker model and usage: unavailable from spawn response.

The [Paramonia reproduction](../../../harness/oddysee-gameplay/evidence/paramonia/AO-PARAMONIA-001.md) captured the baseline failure and confirmed the repair with the same input through contact. The original report stayed blocked in the observer queue. The [completion receipt](h1.json) binds the tested files to the fix commit through Git reconciliation. H2 is the next eligible story.
