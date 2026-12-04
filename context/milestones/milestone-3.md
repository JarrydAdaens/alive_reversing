---
name: milestone-3
description: Integrate upstream pull requests and turn confirmed fork defects into actionable tickets.
metadata:
  owner: "Jarryd Adaens"
  repo: "alive_reversing"
---

# Milestone 3 — Upstream integration and issue triage

Bring the changes from AliveTeam’s open pull requests into the playable
`jarryd/main` branch with original contributor attribution. Review every open
upstream issue against the resulting fork and give each distinct confirmed
defect one actionable ticket in this milestone. This document owns delivery
status. The [branch workflow](../branch-workflow.md) governs integration.

## Story index

| Story | Type | Depends on | Status |
| --- | --- | --- | --- |
| [3.1 — Integrate upstream pull requests](#story-1) | Integration | Pin the fork baseline and upstream PR heads | Not started |
| [3.2 — Triage upstream issues against the playable fork](#story-2) | Verification and ticket intake | Story 3.1 integrated revision for final dispositions | Not started |

## Stories

<a id="story-1"></a>

### Story 3.1 — Integrate upstream pull requests

Start with a dated, paginated inventory of every upstream pull request open
when work begins. Record each PR URL, target branch, exact head revision,
relevant source commit SHAs and their Git authors. Pin the clean playable
`jarryd/main` baseline and compare against its history and behavior. Review
dependencies and overlaps between proposals before deciding integration order.
[AliveTeam open pull requests](https://github.com/AliveTeam/alive_reversing/pulls)

Integrate and test each applicable change through an isolated topic branch.
Preserve author identity when bringing over original commits. Include source
commit SHAs in cherry-pick messages and link the original PR from the
integration record. For a port or combined change, record which parts came from
each source commit, credit the original contributors and link the resulting fork
commits. Keep existing Oddysee save and checkpoint behavior and Exoddus
QuikSave and QuikLoad.

#### Acceptance

- Every PR in the snapshot has an evidence-backed disposition. Integrated
  changes identify their resulting commits in `jarryd/main`. Changes already
  present or superseded identify the equivalent fork commits and explain the
  equivalence. Incompatible alternatives identify the selected implementation
  and show how it covers the shared behavior. Conflicts, missing dependencies
  or failed checks that prevent integration stay visible with a reason and
  remaining work.
- Each integration has source URLs, original commit SHAs and author
  attribution. Any material adaptation explains how the fork changed the patch.
- Record the integrated branch revision and the results of the Windows build,
  engine suite and affected runtime checks. Use disposable game data and saves.
  Run an Oddysee save and load check for gameplay or save changes and exercise
  Exoddus when shared behavior changes.
  [Project checks](../../AGENTS.md#commands-and-constraints)

<a id="story-2"></a>

### Story 3.2 — Triage upstream issues against the playable fork

Take a dated, paginated snapshot of every open issue. Match each report to
the fork’s history, prior issue references, relevant source changes and
existing regression evidence. Retest the reported behavior where its game,
platform, data and reproduction setup are available. Record the exact
`jarryd/main` revision, tested build and evidence. Use the
[Milestone 1 save and load cases](milestone-1.md#story-2) as leads for reports
already investigated and the [gameplay harness](../../harness/oddysee-gameplay/README.md)
where it supports the reproduction.
[AliveTeam open issues](https://github.com/AliveTeam/alive_reversing/issues)

#### Acceptance

- Every issue in the snapshot links to an evidenced disposition. Distinguish
  confirmed fork defects, verified fixes, duplicate reports, feature requests
  or other non-defects, and inconclusive cases. A suspected fix commit or a
  failed attempt to reproduce stays inconclusive until the evidence supports a
  stronger result. Identify blocked cases by the missing data, platform,
  reproduction steps or other prerequisite.
- Add a ticket under this milestone for every distinct confirmed bug still
  present on the tested fork. Give it a stable ID, expected and observed
  behavior, reproduction steps, affected game and environment, exact build
  revision, evidence, upstream links and a check that would verify the fix.
  Link to an existing ticket for the same defect and keep that ticket as the
  single status owner.
- Reconcile the snapshot total with the disposition counts and link confirmed
  defects to their tickets. Keep unresolved investigations visible with their
  next evidence need. Ticket delivery completes the triage story. Each bug’s
  repair has its own status and acceptance.

## Delivery assumptions

The integration revision is the critical dependency for final issue
dispositions. Issue discovery and history comparison can begin during PR
integration. Recheck any provisional disposition affected by a later merge
before recording the final result. The first pass establishes the review
volume. Porting effort depends on how older diffs fit the fork and elapsed
time depends on access to reported saves, custom levels and platforms.
