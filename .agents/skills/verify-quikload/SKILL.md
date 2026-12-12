---
name: verify-quikload
description: Audit Abe's Oddysee rooms or levels for QuikSave and QuikLoad regressions with deterministic staged replays. Use to compare freshly entered gameplay with restored gameplay, exercise room mechanisms, and produce an evidence-backed bug list for later repair.
---

# Verify Oddysee QuikLoad

Run the [scripted auditor](../../../harness/oddysee-gameplay/verify_quikload.py) from the repository root. It runs two uninterrupted controls and two F6 restores in separate stages, aligns them to the same world frame, drives the same inputs, and reports repeated differences, unstable observations, failed outcomes, and missing coverage. Keep this turn focused on verification and the repair handoff.

1. Identify the room by engine level, path, and camera IDs. Use the [gameplay verifier](../../../harness/oddysee-gameplay/README.md) and the converted map inventory. For a level request, set the full level as the plan's `scope` so untested numbered cameras appear in the report.
2. Start from a disposable named fixture in that room or, preferably for a fresh-entry check, a fixture before the entrance with scripted entry into the target. Use the existing Debug game build and the gameplay verifier's staging workflow. Original Steam data, converted assets and any authorized save are input sources. The audit launches the stage copies with private settings and saves. `launch-game` is for the player's own session.
3. Read [cases.md](cases.md) to build the plan and choose behavioral assertions for the room's authored mechanisms. Run a settled entry and save during each relevant active interaction. Extend the route across a checkpoint, a camera boundary, or a level boundary when that transition is part of the requested coverage.
4. Execute the full plan and read `report.json`, the per-case evidence, and the observations around the first divergence. Resolve a rejected F5, unproven rewind, wrong fixture, or misaligned capture when the logged evidence identifies a fix to the scenario. Report repeatable differences separately from unstable or incomplete checks. Confirm the visible or gameplay effect with a scripted outcome or capture before calling a raw state difference a gameplay bug.
5. Hand off the room and phase, first differing frame or pump, affected type or mechanism, the control and restored outcomes, and artifact paths for each actionable finding. Mark downstream symptoms that share the same first divergence. Include clean cases, untested cameras, and mechanisms without a verified outcome. Keep routes, fixtures and evidence local for the repair turn.

```powershell
$data = 'C:\Program Files (x86)\Steam\steamapps\common\Oddworld Abes Oddysee'
python -B harness/oddysee-gameplay/verify_quikload.py `
  --executable build/Source/relive/Debug/relive.exe `
  --game-data $data --converted-from '<trusted converted AO stage or matching Steam directory>' `
  --plan '<local audit plan.json>' --fixture '<disposable named save.sav or .json>'
```

The report and staged logs, traces, and screenshots are under `build/playtests/quikload-audit-*`. Exit `0` means the observed cases matched and the declared camera scope had cases. Exit `1` means a repeatable difference, failed assertion or reproduced reload-only failure. Exit `3` means a prerequisite, unstable run, missing capture, or uncovered camera left checks incomplete. A clean result covers only the inputs, outcomes, and observations in the plan.
