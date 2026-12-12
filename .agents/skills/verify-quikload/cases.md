# Scripted audit cases

The auditor uses the Windows `all-mods` test profile, the native AO recorder, and the regular F5 and F6 input handlers. Both arms take the same manual save. The fresh arm continues without reloading, so death and checkpoint probes begin with the same manual slot. The restored arm can advance the world or cross another checkpoint before loading. The script establishes a backward world-frame transition from F6 and requires the target camera at a matched world frame three frames after the rewind. It compares the same subsequent input pumps, including when one arm pauses, changes cameras, or dies earlier than the other.

## Plan format

See the [armed Paramonia mine plan](../../../harness/oddysee-gameplay/scenarios/quikload-audit-paramonia.json). Its fixture is generated with `timed_mine.py make-fixture` using the template described in the [harness instructions](../../../harness/oddysee-gameplay/README.md). For other rooms, use the named fixture supplied for the requested route. Use `coverage_inventory.py --converted-from <source>` to list camera numbers and authored placements. The engine level numbers are in `coverage_inventory.py`.

| Field | Meaning |
| --- | --- |
| `schema` | Use `1`. |
| `scope` | Optional `[level]`, `[level,path]`, or `[level,path,camera]`. Missing camera cases appear in coverage. |
| `cases` | Ordered scenarios, each with a descriptive `name` and optional `fixture` path relative to the plan. |
| `start`, `target` | `[level,path,camera]` for named restore and F5 respectively. They can differ. |
| `save_step`, `load_step` | Absolute engine input pumps for F5 and F6. Leave enough gameplay for a verifiable rewind. Start with F5 after initial camera entry has settled. |
| `setup_keys`, `between_keys` | Optional absolute `[pump, SDL scancode, down, modifiers]` events before F5 and between F5 and F6. Balance every press with a release in the same phase. `between_keys` run only in the F6 arm. Leave several idle pumps after F5 before applying them, so calibration can see the uninterrupted anchor. |
| `observe_steps`, `probe_keys` | Number of pumps to compare and optional input events relative to the matched anchor, starting at offset zero. |
| `captures` | Sorted screenshot offsets within the comparison window. Use settled frames before and after the event of interest. |
| `exercises` | Labels for the intended gameplay actions. |
| `expect` | Optional `{ "label": "...", "offset": 12, "fields": { "location": [2018,1,3], "count.8": 0 } }`. These are exact assertions against both controls and both restores. A failed control assertion indicates the expected action or outcome was unproven at baseline. |

Trace fields include `world_frame`, `location`, `modal`, `abe.x_fp`, `abe.y_fp`, `abe.health_fp`, `count.<AO type ID>`, `alive.<AO type ID>`, and `pixels` at capture offsets. Each live-object sample is `[x_fp,y_fp,last_floor_y_fp,current_motion,next_motion,previous_motion,health_fp]`, grouped by AO type without relying on object list order. Positions and health use 16.16 fixed point. A zero count is meaningful only on a pump with an object sample. The native trace measures position and motion for objects with live-object fields. For objects recorded only by type, use a screenshot or a follow-up interaction to verify behavior. Pixel hashes can differ due to cosmetic effects, so inspect both BMPs before calling a visual regression.

## Choose interactions from the room inventory

Create one focused scenario for each applicable mechanism. Give each a baseline outcome the script can verify. Include separate save phases for idle and active behavior where the difference matters.

| Mechanism | Save phase and follow-up |
| --- | --- |
| Lifts, pull rings, scanners and other linked objects | Save mid-ride or while attached, operating, or possessed. Continue long enough to check rider motion and direction. Drive the same lever, release the grip, or destroy the owner and verify the dependent object reacts. Include a floor or screen transition when IDs can change. |
| Switches, pressure plates, doors and invisible triggers | Save both before activation and after it where relevant. Drive the trigger or return from another level. Assert the camera reached, spawned object count, or mechanism movement so a stale switch cannot pass an idle census. |
| Mines, rolling balls, portal sequences and ending timers | Save mid-countdown, roll, rescue or ending delay. Compare onset, progress and terminal effects, including health, cleanup and advancement. Run long enough to pass the baseline deadline. |
| Enemies, wells, temporary links and collision | Save during descent, chase, fight, landing, or ejection. Drive loss of the target, re-entry, or collision changes. Look for crashes, duplicate actors, stuck motion, and a missing return to normal behavior. |
| Checkpoints, Restart Path and named Save | Activate a later checkpoint in `between_keys`, then F6. In the common post-anchor probe, exercise death or Restart Path and assert the recovered location. If testing named Save, retain and compare the staged output's checkpoint fields separately. |
| Status board and visible-only effects | Capture digits or the effect at matched frames, then change its underlying value or camera and capture again. Verify the relevant screen region in both controls and both restored runs. |

The inventory is an authored coverage list, including off-route rooms. It does not mark a timer, switch ID, checkpoint pointer, audio cue, or other internal field as verified from a type count. Exercise observable consequences or apply a targeted existing scorer when available, such as the Paramonia mine or Stockyard rock-sack trace checks. State which effects were unobserved, including movie playback, skipped by the native recorder. Rerun the same plan after a repair and compare to the retained evidence and hashes.
