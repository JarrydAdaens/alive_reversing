---
name: milestone-2-campaign-supervisor
description: Run and resume finite Oddysee campaigns with retained results.
---

# Implementation plan — Campaign supervisor

[Milestone 2 H5](../../../milestones/milestone-2.md#h5) owns delivery status.

## Objective

Run a locally specified, finite set of staged fixtures and replays. Preserve scenario identity, outcomes, evidence and progress even when a worker crashes or a campaign stops. Resume only by explicit command.

## Implementation and checks

1. Validate the scenario manifest, unique scenario/profile IDs, bounded queue and worker settings, and SHA-256 identities of supplied build and route inputs. Give workers separate runtime folders. Bind production cases to the existing profile and replay adapters.
2. Persist the run manifest and append durable result events. Classify a violated gameplay assertion, crash, hang, blocked dependency, inconclusive evidence and unrun case. Continue independent cases after any one case fails.
3. Implement status, cancellation and explicit resume from the recorded queue. Preserve partial evidence from interrupted attempts. Bound retries and require changed build, evidence or hypothesis before revisiting an unresolved failure.
4. Track attempts, fix identities and integrated verification. Keep worker builds isolated when repairs run. Verify commit identity against the recorded revision before crediting a repair or repeating integration.
5. Demonstrate a failed process, blocked branch, continued independent success, interruption and resumed completion. Verify deterministic cases with zero model calls and report throughput from measured wall time.

Restore and replay evidence arrives through the harness reports. The supervisor must preserve each adapter's actual result and source identity.

The [campaign CLI](../../../../harness/oddysee-gameplay/CAMPAIGN.md)
executes a bounded, explicitly invoked queue. The [Windows lifecycle report](../../../../harness/oddysee-gameplay/runs/h5-supervisor-final-self-test/report.json)
passed crash and timeout handling, dependency blocking, independent
continuation, cancellation, interruption recovery, process-tree cleanup and
matched fix registration. The integrated campaign used owner-supplied build
artifacts and made zero model calls. The workflow for creating repair
worktrees, applying fixes and integrating their commits remains open.

The integrated follow-up exposed a Windows asset-open failure when a
descriptive case ID lengthened the stage directory. Short, unique stage
names resolved the matched named restore on the same game build. The
lifecycle rerun also verified that long case IDs stay in the journal and
that resumed attempts receive separate stages.
[Runtime retry](../../../../harness/oddysee-gameplay/runs/milestone-2-compact-stage-cdd385a2/state.json)
· [Lifecycle rerun](../../../../harness/oddysee-gameplay/runs/h5-compact-stage-self-test/report.json)
