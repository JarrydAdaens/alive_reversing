---
name: oddysee-gameplay
description: Verify isolated gameplay test profiles and named restoration in Windows Oddysee.
metadata:
  version: "1.0"
  owner: "Jarryd Adaens"
  repo: "alive_reversing"
---

# Oddysee gameplay harness

This verifier runs two staged copies of Abe's Oddysee using the same executable
and source data. It checks the effective mod settings both at launch and after a
real named-save restore.

## Trigger

Run before a Milestone 2 campaign and after changes to profile initialization or
save isolation. See [Milestone 2](../../context/milestones/milestone-2.md#h0)
for scope and acceptance.

## Contract

From the repository root on Windows, substitute local paths and the fixture's
expected engine level, path and camera IDs.

```powershell
python harness/oddysee-gameplay/run.py --game-data 'D:/path/to/stock/ao' --fixture 'D:/path/to/test-save.sav' --expect-camera 2016 20 6
```

| Exit | Meaning |
| --- | --- |
| 0 | Both launches and named restores matched the expected location, checkpoint and effective settings while both processes were alive. |
| 1 | A comparison failed, a game exited early, or runtime evidence missed its deadline. |
| 2 | Missing or invalid command-line arguments. |
| 3 | A required file, tool or usable input was unavailable, or process cleanup failed. |
| 130 | Interrupted. |

The command prints one `PASS` or `FAIL` line and writes
`runs/<id>/report.json`. JSON includes revision and tracked-diff hash at launch,
executable and beside-executable DLL hashes, stock asset hashes, fixture hash,
process IDs and observed game events. The executable hash identifies the
supplied build. Rebuild immediately before the check if the intended source and
binary need to match. Live engine records are in `ao-test-state.jsonl` under each
stage. The named restore is fixture coverage.

## Setup

- Build the executable and place the matching SDL3 DLL beside it. Python 3.11 or
  later, PowerShell and the original Windows Oddysee level/movie data are required.
- Supply an existing disposable named save in retail `.sav` or native `.json`
  format. The verifier copies it under a fixed fixture name. Use an independently
  established destination camera so an unexpected restore fails.
- The two stages are new directories created under the system temporary
  directory or the supplied `--stage-root`. The command defaults to the rendered
  SDL backend. Any override from `SDL_VIDEODRIVER` is recorded. Offscreen runs
  provide only process and state evidence.
- `--converted-from` optionally seeds a stage from a trusted completed stock
  conversion. The original level and movie inputs must have matching hashes.
  The verifier copies and hashes only its `relive_data/ao` tree. Use an untouched
  conversion if the result needs to establish stock gameplay. A previous
  converted tree may contain edited paths even when raw files match.
- Each process starts with opposite on-disk settings to exercise the runtime
  override and keeps its own settings, data, fixture and logs. The verifier checks
  their integrity and terminates its two owned processes after collecting
  evidence. Stage directories are retained for diagnosis. Remove the individual
  stage directories after preserving any evidence you need. Runtime data stays
  outside Git.

## Self-test

```powershell
python harness/oddysee-gameplay/run.py --self-test
```

Checks partial event writes, mismatched profiles and unexpected restored cameras
without launching the game.

## Seam

`config.json` holds the process timeout and poll interval. The game exports
`startup` and `named_restore` records for explicit AO test profiles. The engine
locks the effective built-in preferences, turns off manual QuikSave in vanilla,
and disables the global editor endpoint in both test profiles. Named saves and
automatic checkpoints remain available. The probe uses the production name
loader and creates a normal pause object for the loaded game. Sessions started
through the regular entry point use their existing preferences and QuikSave
behavior. External fan mods selected through `-mod` are a separate content path.

## Reuse map

| Facility | Source and finding |
| --- | --- |
| Existing staging | [StagePlaytest.ps1](../../Scripts/StagePlaytest.ps1) copies only stock level and movie files into a newly allocated directory. Optional StageRoot allows staging on a larger drive. |
| Settings and restore | [ModPreferences.cpp](../../Source/AliveLibAO/ModPreferences.cpp) maps all four built-in preference fields to INI keys. [QuikSave.cpp](../../Source/AliveLibAO/QuikSave.cpp) exposes the separate manual slot and checkpoint operations. [Map.cpp](../../Source/AliveLibAO/Map.cpp) finalizes named restoration and captures the resulting checkpoint. |
| Frame and input | [Engine.cpp](../../Source/relive_lib/Engine.cpp) pumps SDL events in the outer loop and has a resumable RunFrame path for loading and modal updates. [BaseGameAutoPlayer.cpp](../../Source/relive_lib/BaseGameAutoPlayer.cpp) records mapped pad actions, sync points, RNG, events, and object-state comparisons. A mapped input recording needs separate coverage of the OS and control-mapping path. |
| Native recording assets | [RunPlaybacks.py](../../Scripts/RunPlaybacks.py) expects a locally supplied full.ao and uses older launch options. The active worktree and retained build outputs contained no native .ao/.rec recording during H0. The game's converted attract demos supply inputs plus save starts and have different scope and provenance. |
| Retained fixtures | The [QuikSave execution record](../../context/implementation-plans/milestone-1/oddysee-quiksave/plan.md#evidence-and-execution-record) describes prior tailored lift, visibility and Stockyard rock-sack checks. The local build retains the disposable Story 1 retail terminal fixture used for H0. A dedicated bomb reproduction and other fixture starts need their own evidence. |
| Upstream automation | The pinned [bot run guide](https://github.com/MrSapps/alive_reversing/blob/4da137865efc30af780fb42e1de8d38a2543a8b6/Source/Tools/bot_runs/README.md) and [bot design](https://github.com/MrSapps/alive_reversing/blob/4da137865efc30af780fb42e1de8d38a2543a8b6/Source/relive_lib/Bot/BOT_DESIGN.md) show scripted launch, explicit spawn/seed, input/replay files and reports. The AO RuptureFarms example stalls near the start. Its state-reading and rewind decisions are appropriate reuse leads for instrumented runs. The required first black-box playthrough still needs audiovisual control. |

## Paramonia timed-mine regression

Build a disposable observer with the active Windows Debug build configured.
The CMake wrapper temporarily adds the fixture and relaxes keyboard focus for
its synthetic SDL presses. It verifies or restores the original source bytes
before exiting. Use it while the named source files are idle. Rebuild the regular
executable after creating the disposable binary.

```powershell
python -B harness/oddysee-gameplay/timed_mine.py build "$env:TEMP/relive-paramonia-candidate"
python -B harness/oddysee-gameplay/timed_mine.py observe "$env:TEMP/relive-paramonia-candidate/relive.exe" '<stock AO data>' '<trusted converted AO stage>' 'build/milestone-1-outstanding/ao/story1-elum-foot.json'
```

The fixture template is a local, disposable named-save asset. The observer
builds a separate Paramonia starting position from it. Each run has its own
stage, log, input trace, raw framebuffer and JSON report under the module's
ignored run directory. Supply `--expected failed` when running a known failing
baseline to require the recorded exact type mismatch. A missing asset or result
makes the case inconclusive. See [AO-PARAMONIA-001](evidence/paramonia/AO-PARAMONIA-001.md)
for the observed baseline and candidate.

## Controller recordings

Start a game in Oddysee to record controller gameplay automatically. **Input Recording**
defaults to On, including for existing settings without the key. Turn it Off under
**Options → Mods**. Both automated test profiles keep recording Off.
The pause menu shows `REC PAUSED` with a flashing red dot while a session is active.
Recordings contain controller gameplay actions. Keyboard actions and menu navigation are excluded.
Current recordings also save the random seed at each gameplay step. Older
recordings still replay and verify rescue totals at each sealed outcome.

Completed checkpoint, death and ending chunks are numbered `.jsonl` files under
`ao-input-recordings/<session>/` in the game's working directory. Death recovery
continues in the next chunk. Manual loads, QuikLoad, Restart Path and accepted quit
discard the current chunk and journal the transition. Earlier completed chunks remain.
`recovery/` holds active prefixes. A main-thread engine fatal seals the prefix
as a `.crash` file when the stream can be closed.
A leftover `.pending` file has an unknown interruption cause unless a transition
journal or separate process evidence establishes it. Read complete lines only.
Keep raw captures, diagnostics and save files local.

Run the following from a staged data directory using the recording's game data and
mod settings. An executable fingerprint identifies the source build. A replay on a
different build verifies the same gameplay state and outcome and logs the build change.

```powershell
.\relive.exe AO "-ao_controller_replay=C:/local/capture/000002.jsonl"
```

Keep the earlier numbered chunks beside the selected chunk. Playback fast-forwards
through that prefix, verifies the selected chunk's start, and exits at its checked outcome.
For a named-save origin, supply the matching staged `.sav` or `.json` using
`-ao_controller_start_save=<save name>` without the extension. The replay verifies
the decoded save fingerprint. New Game and named saves are direct playback starts.
Recordings after QuikLoad, Restart Path or level select preserve start provenance for
diagnosis and require a reproducible start before H3 can use them. If a recording
depended on keyboard gameplay, validate the controller-only replay before using it as a fixture.

## Native Paramonia replay

Use the regular game build with SDL3.dll beside it. Generate the disposable
named fixture with the same template as the timed-mine check.

```powershell
python -B harness/oddysee-gameplay/timed_mine.py make-fixture '<fixture template>' '<disposable Paramonia save.json>'
python -B harness/oddysee-gameplay/replay.py --executable '<relive.exe>' --game-data '<stock AO data>' --converted-from '<trusted converted AO stage>' --profile all-mods --fixture '<disposable Paramonia save.json>' --keys harness/oddysee-gameplay/scenarios/paramonia-replay-keys.json --expectations harness/oddysee-gameplay/scenarios/paramonia-replay-expectations.json --probe-keyboard --probe-divergence
```

The capture starts from the Paramonia path 1, camera 3 fixture. Abe settles on
the stock floor, takes a manual save, arms the mine, and dies. After the game
restores the save, the script navigates the pause menu, runs left into camera 2,
and uses F6 to return to camera 3. Keyboard events enter through the scancode
and binding handlers. The input fixture uses a scripted keyboard and skips the
window focus check while recording. Real keyboard input can be captured with
`-record=<file>` and a test profile in a foreground game window. Strict
test-profile recordings use the keyboard path and leave physical controllers
closed. The native recorder skips movie playback during capture and replay.

Replay steps count active engine event pumps, including pause inputs. Resource
wait pumps neither advance the step nor consume records. The game frame can
rewind on restore. The observed epoch increments on each backward game-frame
transition. The stream records gameplay state, pad masks, ordered keys and
modifiers, random values, clock values and object state. A finish marker
establishes complete playback, and the first detected divergence includes the
replay step and file position. Ordinary AO and AE recordings retain their
previous format.

The runner launches two normal playbacks and an uncapped playback in separate
stages. It compares engine state and ordered gameplay expectations, and
reports timings and hashes under `runs/`. Pass `--recording <segment.ao>`
instead of `--keys` to repeat a retained native recording. `--record-only`
keeps the capture for later use after validating profile readback, any named
restore and supplied expectations. Set `--stage-root` to a writable directory
with room for the stage copies. `--probe-keyboard` posts Windows keystroke
messages to the owned playback window and requires the engine to observe and
ignore them. `--probe-divergence` makes a separate copy with an altered
first state and checks that the run fails at the expected replay step.

The [Paramonia replay evidence](evidence/paramonia/AO-PARAMONIA-REPLAY.md)
records the observed checkpoints and the tested build.
