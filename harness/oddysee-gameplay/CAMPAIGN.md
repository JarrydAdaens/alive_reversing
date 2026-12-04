# Oddysee campaign supervisor

Use the [campaign manifest template](campaign.example.json) to select a
finite set of cases and a built executable. Fill in the SHA-256 of the
executable and its adjacent SDL3.dll. Use an isolated staged conversion of
the same stock Oddysee data. Resolve paths relative to your manifest. Pass
a fresh evidence directory for each integrated build.

```powershell
$campaign = 'harness/oddysee-gameplay/campaign.py'
$evidence = 'harness/oddysee-gameplay/runs/campaign-example'
python -B $campaign start --manifest 'build/campaign.json' --run-dir $evidence
python -B $campaign status --run-dir $evidence
python -B $campaign cancel --run-dir $evidence
python -B $campaign resume --run-dir $evidence
```

Run status and cancel from another terminal while a campaign is active.
Cancellation stops owned process trees. The next invocation requires an
explicit resume. A stop preserves completed outcomes, partial logs and
stages. An interrupted case can run again up to three total attempts.
Each invocation receives the manifest's wall-clock budget. A case timeout
marks the specific case failed and allows independent cases to continue.
On Windows a Job Object contains the adapter and its game descendants, so
closing the supervisor also closes owned processes.

| Manifest field | Behavior |
| --- | --- |
| `workers` | From one to five active scenario workers. Each worker gets a verified copy of the supplied build and a private attempt directory. A replay case can launch its own concurrent replays. |
| `depends_on` | Case IDs that must pass before this case runs. Declare only real prerequisites. Add independent fixture starts as separate cases. |
| `profiles` | Run the named-restore profile check with a `fixture` and an independently known `expect_camera`. |
| `replay` | Supply a `profile`, `expectations`, and either `keys` or a retained `recording`. Add `fixture` for a named start. Set `record_only` with a key script to capture without subsequent playback. |
| `gap` | Record a known blocker with `reason`. The outcome remains blocked. |

The default stage root is under the current temporary directory. Choose a
short path on a larger drive with `--stage-root` when needed. The supervisor
uses short, unique runtime directories so descriptive case IDs stay in the
journal without lengthening engine asset paths. Each attempt retains its argv
and adapter stdout under the evidence directory. Engine logs, rendered
captures and staged inputs remain at the recorded runtime paths. Campaign
state is written atomically. The status counts distinguish passed, failed,
blocked, inconclusive and unrun cases. The summary reports successful replay
steps per campaign second and model calls as separate values.

Completed failures stay recorded on an ordinary resume. For a justified
repeat on the same inputs, pass `resume --retry <case> --evidence <file>
--hypothesis '<distinct reason to retry>'`. The same evidence hash can
justify one retry for a case. Use a new campaign for changed source,
adapters, recordings, fixtures or binaries.

A repair verified through a separate worktree and integrated through the
authorized branch workflow can be registered with `record-fix --case
<passed-case> --defect <stable-id> --commit <full-sha> --before <failed-report>`.
The commit must already be an ancestor of the tested revision. The failed
and passing reports must identify different executables using matching stock
data, conversion, fixture and case expectations. Replay reports must also
match profile and input. The journal links both reports by hash and
deduplicates by defect and commit. Repair edits, commits and integration
are performed separately.

| Exit | Meaning |
| --- | --- |
| 0 | All cases passed, or a status, cancel or fix-registration command succeeded. |
| 1 | The finite queue finished with one or more failed, blocked or inconclusive cases. |
| 2 | The campaign stopped on cancellation, interruption or budget exhaustion. |
| 3 | The manifest, inputs, evidence or campaign state prevented the operation. |

Run `python -B harness/oddysee-gameplay/campaign_self_test.py` to exercise
the supervisor with synthetic workers. Use the production case reports to
verify an exact Oddysee build.

## Lifecycle verification

The Windows self-test terminated a synthetic crashing worker and reported
its dependent as blocked. An independent worker passed in the same campaign.
Cancellation preserved an incomplete attempt and a later explicit resume
ran that case again. The captured lifecycle finished with three passes, two
failures including a hang, two blocked cases and zero model calls. The
self-test also exercised abrupt supervisor interruption, duplicate writer
rejection, retry bounds, wall-budget exhaustion, termination of a nested
child process and deduplication of matching fix evidence.
[Local lifecycle report](runs/h5-supervisor-final-self-test/report.json)
