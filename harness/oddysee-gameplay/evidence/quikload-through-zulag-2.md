# Oddysee QuikLoad audit through Zulag 2

All 491 numbered cameras in scope completed a matched-frame comparison. The inventory includes 32 synthetic airborne starts. 136 screen comparisons matched throughout, and 355 recorded a difference in state or pixels. The findings below state which differences had a demonstrated gameplay or visible effect.

Scope covers numbered gameplay cameras from New Game through the end of Zulag 2, including authored side rooms. Zulag 3 and later paths are outside scope. Reachability of every authored camera requires a route check.

The Windows Debug runs use isolated all-mods stages and the native recorder. Each completed comparison uses a calibration run, two uninterrupted controls and two F6 restores aligned to the same world frame. Most cases use synthetic named fixtures placed from converted collision geometry. The New Game cases traverse the opening with recorded inputs. Chapter transitions, active mechanisms, and continuous progression from the opening to Zulag 2 require their own evidence.

Build SHA-256 `df11f4136df0854fcbfe1d5b4ebf629f3ca8ffc82a04d43d825770af3c6aaeeb`. All main batches used the rendered Windows backend and the same converted assets (SHA-256 `f96515938e9a2e5bae8d494666dfbe94ff7671d27248ddc111f8c5a690611480`). The staged seed matched all 125 installed stock level and movie files by hash. Sound behavior and movies are outside the recorded comparisons.

To rerun a fixture case, pass its scenario and fixture to the auditor from the repository root. The campaign launchers reuse isolated stage assets and call the same verifier. The New Game plans need their retained no-fixture adapter in `build/audit_campaign_real_opening.py` or the named route-specific script.

```powershell
python -B harness/oddysee-gameplay/verify_quikload.py --executable build/Source/relive/Debug/relive.exe --game-data build/playtests/save-77-remaining/assets --converted-from build/playtests/save-77-remaining/assets --plan "<scenario.json>" --fixture "<fixture.json>"
```

The records below distinguish repeatable state differences, unstable comparisons, and failed setup. A pixel digest mismatch or live-object field difference alone is a lead. A matched case establishes only the states and outcomes actually observed.

## Findings with a verified effect

### MON-01. F6 interrupts the chime-lock interaction and duplicates its objects

Monsaic Lines, 2017/2/3. Start from the retained named fixture, hold Chant at pumps 50–150, F5 at 166 and F6 at 197. The common observation starts at world frame 160, control pump 169 and restored pump 203. Both controls keep Abe in chant motion 150 and show teal effects progressing to the bells. Both restores start with Abe in motion 151, then return him to idle. At offset 10 the same X input continues the bell interaction in controls and sends Abe into ground movement after F6. The first object divergence is at the anchor. One chime lock and three bells become two locks and six bells, and one possession flicker becomes zero. The bell motion and Abe response are downstream of the first divergence. A pre-chant save in the same room also duplicates the lock and bells. The plan does not assert solving the door.

Start with the lock's authored placement GUID `{0202048C-00000000-0000-00000000}`, `ChimeLock::CreateFromSaveState`, and the order of TLV state restoration and camera spawning in `QuikSave::RestoreBlyData`. Check the actor-control handoff through the same interval. The duplicate and the interruption are both reproduced, with their causal relationship still to be determined. [Plan](<../../../build/playtests/campaign-monsaic/active/chime-lock-after-chant/scenario.json>) · [Four-trial observations](<../../../build/playtests/campaign-monsaic/active/chime-lock-after-chant/observations.json>) · [Matched captures](<../../../build/playtests/campaign-monsaic/active/chime-lock-after-chant/control-vs-restore.png>)

### MON-02. F6 duplicates slingshot Mudokons

Monsaic Lines, 2017/1/9. Both controls have one type 90 actor. Both restores have two actors with identical live fields at the same position from world frame 37, control pump 46 and restored pump 80. The duplicate persists across all 140 observed pumps, including a greeting. The same 1-to-2 increase occurs in 2017/1/2, 2017/1/11 and 2017/3/2. This establishes a duplicated live actor. Shooting, password responses and route access remain unverified. Check `SlingMudokon::CreateFromSaveState` and the corresponding camera TLV spawn suppression. [Greeting plan](<../../../build/playtests/campaign-monsaic/active/sling-mudokon-greeting/scenario.json>) · [Four-trial observations](<../../../build/playtests/campaign-monsaic/active/sling-mudokon-greeting/observations.json>)

### Opening route and switch probes

The New Game route includes the opening corridor, hoist, first door, Packaging walkway, mine room, electric gate corridor and a separate entry into the barrel secret. Camera 9 initially delayed F5 during doorway motion. A second case saved at pump 905 in the same room and completed the comparison. The prior timing error remains in the ledger for diagnosis. [Opening cases](<../../../build/playtests/campaign-real-opening-v2/results.json>) · [Camera 9 retry](<../../../build/playtests/campaign-real-opening-v3/results.json>)

RuptureFarms 2016/15/4 includes saves before, during and after pulling lever 3. All four arms reached Abe's lever-use motion 101 when the plan called for it, and matched the subsequent Abe position, health and motion sequence. The follow-up stayed in camera 4, so the electric wall in camera 5 remains unverified by this test. Mudokon prior floor Y and Snooz particles diverged from the anchor in all three cases. The first-secret capture pair also shows different electric arcs at the same world frame on the lower platform. The arc image alone does not establish a change in collision or danger. [Lever trials](<../../../build/playtests/campaign-opening-active/results.json>) · [Opening capture review](<../../../build/playtests/campaign-real-opening-v2/review.png>)

### Opening checkpoint and mine retry

Save in RuptureFarms 2016/15/3 at pump 1970. In the restore arm, follow the retained jump and walking sequence through the camera 4 Sacred Stone, then F6 at pump 2180. At matched world frame 1895, the control is at pump 1973 and the restored arm is at pump 2186. In both controls and both restores, selecting Restart Path returns Abe alive to camera 3 by offset 110. The extra run that activates the new stone and skips F6 rewinds through Restart Path and stays in camera 4. This isolates rollback of the checkpoint choice from success of the traversal itself. [Checkpoint plan](<../../../build/playtests/campaign-opening-checkpoint/restart-path/scenario.json>) · [Four trials](<../../../build/playtests/campaign-opening-checkpoint/restart-path/observations.json>) · [Later checkpoint control](<../../../build/playtests/campaign-opening-checkpoint/restart-path/new-checkpoint-control-summary.json>)

A separate New Game branch from the same saved room drops Abe into the mines. All four trials show zero health at offset 74 and return Abe alive in the same room at offset 285. The death and return assertions match. Dove and death-bird counts diverge from offset 131. Their traces are retained as a visual lead. [Mine retry observations](<../../../build/playtests/campaign-opening-mine/mine-retry/observations.json>)

## Stockyard Escape, Free-fire Zone and Stockyard Return

Results recorded for 69 of 69 numbered cameras in levels 2020 and 2021. Sweep statuses: 64 differences, 5 matched.

Executable SHA-256 df11f4136df0854fcbfe1d5b4ebf629f3ca8ffc82a04d43d825770af3c6aaeeb. Revision 887a207a3583a7052b7cbf2b437f3d3cf9477953. See [build/playtests/campaign-yards/desktop/coverage.json](<../../../build/playtests/campaign-yards/desktop/coverage.json>) for build, asset and fixture fingerprints, authored locations and mechanism inventory, comparison offsets, first values, and blocked attempts.

Full-level rerun plans and inventory checks: [Escape plan](<../../../build/playtests/campaign-yards/desktop/plan-2020.json>), [Escape coverage](<../../../build/playtests/campaign-yards/desktop/coverage-2020.json>), [Return plan](<../../../build/playtests/campaign-yards/desktop/plan-2021.json>), [Return coverage](<../../../build/playtests/campaign-yards/desktop/coverage-2021.json>). The auditor inventory reports cases for 52/52 Escape and 17/17 Return cameras.

The sweep used collision-derived disposable named entry and 36 observation pumps per camera. Each calibrated case includes two controls and two F6 restores. The active rock checks reused the Stockyard rock-sack route. Continuous entrance, pursuit, possession, door, well, portal, checkpoint, and level-exit outcomes remain unverified unless specified. Movies and audio were outside capture.

### SY-01. QuikLoad removes Stockyard rocks on the ground and in flight

Both F6 arms dropped the rock while both continuous controls retained it at the same camera and frame. The ground-rock restore subsequently spawned a new rock from the sack, which the shared pickup and throw sequence did not use. The airborne-rock restore removed four remaining projectile samples. Exact gameplay object-count and position assertions establish the missing objects. Capture hashes differ, including visible changes in environmental sparkles.

| Room and phase | F5/F6 pumps | First differing world frame and aligned pumps | Both controls | Both restores |
| --- | --- | --- | --- | --- |
| 2020/3/3, stopped after the sack dropped a rock | 55/82 | 49, control 58, restore 88, rewind 83 | One eRock_70, x/y FP 230134777/52395520. Floor rock disappears at offset 31 after pickup. Throw produces one from offsets 86 to 130. No additional throw produces a projectile. | Zero rocks at anchor. The sack produces one at offset 11 at x/y FP 227763712/49152000. One rock remains sampled through offset 219. |
| 2020/3/3, after releasing the throw | 184/202 | 178, control 187, restore 208, rewind 203 | One eRock_70, x/y FP 236486144/53306112. It exists through frame 181 and then expires. | Zero rocks from the first compared frame. |

Replay [build/playtests/campaign-yards/active-rock/plan.json](<../../../build/playtests/campaign-yards/active-rock/plan.json>) with [build/playtests/campaign-yards/active-rock/fixture.json](<../../../build/playtests/campaign-yards/active-rock/fixture.json>). [build/playtests/campaign-yards/active-rock/report.json](<../../../build/playtests/campaign-yards/active-rock/report.json>) links per-case logs, recordings and observations. Inspect case-001/observations.json and captures at fresh 58 / reload 88, and case-002/observations.json and captures at fresh 187 / reload 208. In case 001 the pickup assertion samples one frame early at offset 30 in both controls, with the successful pickup visible in the trace at offset 31. Later rock, throwable-indicator and Abe motion differences share this route divergence.

Repair lead. Inspect Source/AliveLibAO/Rock.hpp and Rock.cpp. AO Rock has state, previous position, collision line, bounce count and shimmer timer, with no save override declared. Source/AliveLibAO/QuikSave.cpp dispatches RockSack and Grenade and lacks Rock dispatch. AE already has Rock save and restore in Source/AliveLibAE/Rock.hpp and Rock.cpp. Preserve ground pickup eligibility, throwable accounting, projectile velocity and collision state. Check that the sack cannot spawn a replacement while an uncollected original remains active.

### SY-02. Slog omits a head raise after QuikLoad

At 2020/4/3, F5 at pump 43 and F6 at pump 63 rewound at pump 64. Both controls were in Slog motion 6 (MoveHeadUpwards) for offsets 8 through 14, world frames 45 through 51. Both F6 runs remained in idle motion 0 for this interval. First differing pumps were control 54 and restore 77. Position, next motion and health matched at first difference. Matched captures at control pump 56 and restored pump 79 show the changed head pose on the upper-left ledge. The same motion difference repeated in 2020/4/5 on the camera sweep. Combat or route effects are unverified.

Use [build/playtests/campaign-yards/active-slog/plan.json](<../../../build/playtests/campaign-yards/active-slog/plan.json>) with the fixture in [build/playtests/campaign-yards/desktop/evidence/2020-04-03/attempt-1/](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-03/attempt-1>). [build/playtests/campaign-yards/active-slog/report.json](<../../../build/playtests/campaign-yards/active-slog/report.json>) retains observations and captures under case-001. The early scenario label says turn, but motion 6 in Slog.hpp is MoveHeadUpwards. Check the AO Slog-specific random cursor sSlogRndSeed_9F11C4 and the saved AI timers in Slog.cpp. The cursor is a source lead pending proof of the first differing branch.

### SY-03. Scrab walks away instead of howling after QuikLoad

At 2020/6/5, use the second collision-derived fixture. F5 at pump 43 and F6 at pump 63 rewound at pump 64. Both controls entered motion 20 (HowlBegin) at world frame 54, control pump 63. Both F6 runs instead entered motion 10 (StandToWalk), restore pump 86, and began walking by frame 57. At frame 84 the controls were at x=38666240 and ending the howl, while both restores were still walking at x=34553563. The positions differ by 62.75 game units. Health and y position matched. Comparison confirms changed motion and patrol position. Player detection, damage and audio were outside the probe. Initial animation changes in 2020/6/2 and 2020/6/4 are related leads with distinct motions.

Use [build/playtests/campaign-yards/active-scrab-retry/plan.json](<../../../build/playtests/campaign-yards/active-scrab-retry/plan.json>) with the fixture in [build/playtests/campaign-yards/desktop/evidence/2020-06-05/attempt-2/](<../../../build/playtests/campaign-yards/desktop/evidence/2020-06-05/attempt-2>). [build/playtests/campaign-yards/active-scrab-retry/report.json](<../../../build/playtests/campaign-yards/active-scrab-retry/report.json>) records the assertion. Compare case-001/observations.json at offsets 17, 20, 35 and 47. Inspect the saved AI timers, random sequence and the brain decision preceding HowlBegin in Source/AliveLibAO/Scrab.cpp. The first spawn attempt was killed before F5 in both setups, so the F6 comparison used the second fixture.

### Stockyard Return cross-path check

Abe walked from 2021/2/4 to 2021/3/1 at calibration pump 86. F6 at pump 108 rewound to 2021/2/4 at pump 109. All four post-anchor trial routes returned to 2021/3/1 with full health at observation offset 57. Pixel hashes differed at offsets 3 and 43, with no measured actor-state differences. The earlier attempt held movement too long and took fatal damage before F6, so the comparison released the key sooner. [build/playtests/campaign-yards/active-return-transition-retry/report.json](<../../../build/playtests/campaign-yards/active-return-transition-retry/report.json>).

The stock command-line auditor independently reproduced both Stockyard rock cases. [Independent report](<../../../build/playtests/quikload-audit-a38aa07c1870482ca30bafa1de753e3f/report.json>)

## Paramonia and Scrabania

The settled-entry audit uses disposable named saves positioned on authored collision lines. It compares two uninterrupted F5 controls and two F5/F6 restores over 36 matched-frame input pumps. These cases cover the reported traces and captures. Continuous traversal, mount and movement phases, checkpoint retries, door and lift use, predator pursuit, timer completion, and rescue interactions require separate cases.

Eleven numbered screens have no standing fixture. Ten have no authored objects or local collision. Paramonian Temple path 1, camera 5 is a bat shaft. The airborne retries use F5 at pump 34 and F6 at pump 48 with 15 pumps of comparison. The entries below supersede standing-fixture gaps as the retries finish.

Evidence is under `build/playtests/campaign-temples/`. Reproduce a case individually with `verify_quikload.py`, its `scenario.json` and `fixture.json`, the Debug build, the Steam game-data path, and the converted asset stage `build/playtests/save-77-remaining/assets`. The campaign wrapper is `build/audit-through-zulag2-temples.py`. The executable, SDL, and asset hashes are in `coverage.json`, which also lists each numbered camera and its authored objects.


### AO-QL-PARAMONIA-HONEY-01

**Visible restore regression in Paramonia path 2, camera 4.** At world frame 37, which matches control pump 46 and restore pump 69, both controls have one `eHoney_47` object and both restores have zero. The matched capture three pumps later shows the orange honey pool on the walkway in the controls and bare boards after F6. The hanging sack and Abe remain visible in both. This establishes a visible missing object. Elum's feeding behavior was outside this run.

- Start from `fixture.json` beside the scenario, with Abe at world coordinates (1477, 322). F5 at pump 43, wait idle, F6 at pump 63. Both restores reach the same camera and satisfy the living-Abe assertions. [Scenario](<../../../build/playtests/campaign-temples/evidence/2018-02-04/attempt-1/scenario.json>) / [Fixture](<../../../build/playtests/campaign-temples/evidence/2018-02-04/attempt-1/fixture.json>) / [Four trial traces](<../../../build/playtests/campaign-temples/evidence/2018-02-04/attempt-1/observations.json>)
- The montage uses the control, restore, and changed pixels from left to right. The honey result is the bottom row. Differences in airborne specks also appear in this capture. [Matched captures](<../../../build/playtests/campaign-temples/first-differences.png>)
- Follow the authored Honey TLV through `Honey.cpp`, the restore factory in `QuikSave.cpp`, and object replacement in `HoneySack::VUpdate`. `Elum::FindHoney` looks for a live Honey object, so a follow-up case should verify that Elum detects and responds to the restored pool, and that legitimate pool removal on sack impact still holds.

The same visible omission reproduces in Scrabania path 4, camera 3, which has an authored honey pool and bee nest with no hanging honey sack. Both controls have one Honey object at frame 37 and both restores have zero through offset 35. The two matched screenshots show bare ground where the pool is visible in the controls. This reproduction narrows the suspect path to Honey itself. [Fixture and scenario](<../../../build/playtests/campaign-temples/evidence/2022-04-03/attempt-1>) / [Matched images](<../../../build/playtests/campaign-temples/scrabania-honey.png>)

### AO-QL-PARAMONIA-MINE-01

The active timed-mine case at 2018/1/3 verifies mine, explosion, and Abe's death on the current executable. All four trials have a mine and no explosion at frame 155. All four detonate at frame 156. Abe has zero health at frame 158 in both controls and restores. F5 was at pump 92, F6 at pump 115, and the matched anchor was frame 86 at control pump 95 and restore pump 121.

The control has two `eSnoozParticle_87` objects at the anchor, while the restore has zero. This difference is also present in the settled case, where the capture montage shows the missing Z particles near the sleeping Slig. Treat it as a shared visual lead. The mine's outcome assertions all passed. [Active scenario](<../../../build/playtests/campaign-temples/active-paramonia-mine/scenario.json>) / [Evidence](<../../../build/playtests/campaign-temples/active-paramonia-mine/result.json>) / [Settled capture montage](<../../../build/playtests/campaign-temples/first-differences.png>)

### Other reviewed visual differences

Matched capture offsets in 2018/1/1 show small background decoration and ground debris differences. At 2018/1/2, blue airborne particles occupy different positions across arms. Both cases show Abe standing at the same point. The screenshots establish cosmetic differences, and these cases have no demonstrated gameplay effect. [Capture montage](<../../../build/playtests/campaign-temples/first-differences.png>)



### AO-QL-PARAMONIA-STOPPER-01

**Visible restore regression after releasing the rolling ball in Paramonian Temple path 2, camera 12.** Start with Abe standing on the plate at world coordinates (5486, 325), F5 at pump 35, F6 at pump 47. At matched world frame 29 (control pump 38, restore pump 53), stopper object `eRollingBallStopper_60` is at (5686, 375) in both controls and (5677, 395) in both restores. The control keeps one `eRollingBallStopperShaker_58`; both restores have zero. Both persist through offset 94. The restored captures show the diagonal stopper plank missing from its control position on the right. [Scenario](<../../../build/playtests/campaign-temples/active-paramonia-ball/during-release/scenario.json>) / [Fixture](<../../../build/playtests/campaign-temples/active-paramonia-ball/during-release/fixture.json>) / [Trace summary](<../../../build/playtests/campaign-temples/active-paramonia-ball/during-release/result.json>) / [Matched images](<../../../build/playtests/campaign-temples/active-paramonia-ball/during-release/screens.png>)

The released ball's captured motion and the death timing match the controls. At frame 53 the ball's fixed-point position is (355657728, 21298688) and Abe has zero health in both arms. The changes in death particles at offset 77 occur later than the stopper difference. The Paramite's first-frame X difference is less than one hundredth of a world unit. Investigate the stopper's restore state and its dependent shaker, then verify the repaired visuals while keeping the ball and death timing.

The separate pre-trigger case starts Abe at x=5452 and uses Right after the matched anchor. The plate releases the stopper and the ball in both arms. At world frame 68 the ball's X is 368595968 fixed point in both arms, and at world frame 89 both show zero Abe health. The tiny one-frame Paramite difference, generic object count, and pixels are recorded in the report for that run. [Pre-trigger evidence](<../../../build/playtests/campaign-temples/active-paramonia-ball/before-trigger/result.json>)


### AO-QL-PARAMONIA-BEES-01

**Gameplay and visual regression in Paramonian Temple path 2, camera 5.** Start Abe at (2549, 1278) and idle. F5 at pump 43 and F6 at pump 63. Both controls and both restores agree on Abe's health at the matched world frame 37 (control pump 46, restore 69). Both controls have `eBeeSwarm_95` count 1 and Abe in `Motion_140_BeesStruggling`. Both restores have zero swarms and Abe idle at the same coordinates. At offset 8 (world frame 45, control pump 54, restore 77), control health drops from 55706 to 45876 in 16.16 units. Both restores stay at 55706. The first row of the montage shows the control swarm surrounding Abe and the restored Abe standing without bees. [Fixture and scenario](<../../../build/playtests/campaign-temples/evidence/2019-02-05/attempt-1>) / [Observed outcomes](<../../../build/playtests/campaign-temples/evidence/2019-02-05/attempt-1/observations.json>) / [Matched images](<../../../build/playtests/campaign-temples/temple-differences.png>)

Inspect the active `BeeSwarm` and its chase target relative to the saved `BeeSwarmHole` and Abe's restore motion. Verify continued attack and matching damage deadlines after loading. Then cover swarm release, death, and screen transition cleanup.

### AO-QL-PARAMONIA-MEAT-01

**Visible missing throwable in Paramonian Temple path 2, camera 7.** Start Abe at (3573, 805) and idle. F5 at pump 43 and F6 at pump 63. At frame 37 (pumps 46/69), both controls have one `eMeat_54` at (3584.2773, 732) in trace coordinates. Both restores have zero through offset 35. The matched montage shows the loose red meat near Abe's foot in the control and bare floor after restore. The control's later single particle at offset 12 may be associated with the omitted object. The hanging meat sack survives. Pickup and baiting were outside the case. [Fixture and scenario](<../../../build/playtests/campaign-temples/evidence/2019-02-07/attempt-1>) / [Observations](<../../../build/playtests/campaign-temples/evidence/2019-02-07/attempt-1/observations.json>) / [Matched images](<../../../build/playtests/campaign-temples/temple-differences.png>)

Inspect the separate meat-sack and dropped-meat capture/factory paths in `QuikSave.cpp` and shared throwable code. Add a recovery case that picks up or uses the same meat after both control and restore.

### AO-QL-PARAMONIA-CHIME-01

**Visible duplicated chime parts after F6 in Paramonian Temple.** The repeated cases are path/camera 2/8, 4/6, 5/2 and 7/5. In each room, F5 at pump 43 and F6 at pump 63. At frame 37, both controls have one `eChimeLock_14` and three `eBells_13`. Both restores have two locks and six bells through the whole 36-pump comparison. In 2/8 and 4/6 the matched images show an extra visible clapper beside the central bell clapper. The remaining bells largely overlap in the image. Treat the doubled bells as dependent on the second lock. Chime response and door unlock were outside the comparison. [2/8 evidence](<../../../build/playtests/campaign-temples/evidence/2019-02-08/attempt-1>) / [4/6 evidence](<../../../build/playtests/campaign-temples/evidence/2019-04-06/attempt-1>) / [5/2 evidence](<../../../build/playtests/campaign-temples/evidence/2019-05-02/attempt-1>) / [7/5 evidence](<../../../build/playtests/campaign-temples/evidence/2019-07-05/attempt-1>) / [Matched images](<../../../build/playtests/campaign-temples/temple-differences.png>)

All rooms with the same trace signature so far are [2019/2/8](<../../../build/playtests/campaign-temples/evidence/2019-02-08/attempt-1/observations.json>), [2019/4/6](<../../../build/playtests/campaign-temples/evidence/2019-04-06/attempt-1/observations.json>), [2019/5/2](<../../../build/playtests/campaign-temples/evidence/2019-05-02/attempt-1/observations.json>), [2019/7/5](<../../../build/playtests/campaign-temples/evidence/2019-07-05/attempt-1/observations.json>), [2023/2/4](<../../../build/playtests/campaign-temples/evidence/2023-02-04/attempt-1/observations.json>), [2023/3/5](<../../../build/playtests/campaign-temples/evidence/2023-03-05/attempt-1/observations.json>), [2023/4/5](<../../../build/playtests/campaign-temples/evidence/2023-04-05/attempt-2/observations.json>), [2023/5/8](<../../../build/playtests/campaign-temples/evidence/2023-05-08/attempt-1/observations.json>), [2023/6/4](<../../../build/playtests/campaign-temples/evidence/2023-06-04/attempt-1/observations.json>), [2023/7/1](<../../../build/playtests/campaign-temples/evidence/2023-07-01/attempt-2/observations.json>), [2023/8/4](<../../../build/playtests/campaign-temples/evidence/2023-08-04/attempt-1/observations.json>), [2023/9/5](<../../../build/playtests/campaign-temples/evidence/2023-09-05/attempt-1/observations.json>). Compare authored map creation and `ChimeLock::CreateFromSaveState` placement identities. After correcting the count, verify that a single authored chime responds to its complete song and opens the expected door on schedule.

### Paramite web descent retest

Paramonian Temple path 5, camera 4. Start on the lower walkway at (4451, 1278) and walk left from pump 24 to 47, crossing x=4436 after the authored ambush has initialized. An idle start to its left never triggered the descent. The crossing baseline enters `Motion_20_SurpriseWeb` by pump 92, when the replay detects the target at world frame 83. F5 at pump 93 and F6 at pump 106. At matched frame 87 the target Paramite is descending in both controls and restores. Its full recorded movement through landing and the later Paramite motions match. A screenshot differs at offset 78 (frame 165) and the rope object count differs at offset 92 (frame 179). No gameplay effect was established from these later differences. [Scenario](<../../../build/playtests/campaign-temples/active-paramite-web-crossing/probe/scenario.json>) / [Result](<../../../build/playtests/campaign-temples/active-paramite-web-crossing/probe/result.json>) / [Observations](<../../../build/playtests/campaign-temples/active-paramite-web-crossing/probe/observations.json>)



### Bat traces in the temple shafts

The airborne Paramonian Temple case at path 1, camera 5 captures bat sprite positions and wing poses that differ at both matched offsets. The observed object counts and Abe trace match for all 15 comparison pumps. Abe is offscreen in these captures. The room still needs a lift traversal check with visible Abe and an attack outcome.

In Scrabanian Temple path 5, camera 2, settled F5 at pump 43 and F6 at pump 63 yield five bats in both controls and four in both restores from offset 14 through 35 (first world frame 51, control pump 60, restore pump 83). The visible bats have different placements in the matched captures. Abe's health and location match. Inspect the bat lifetimes, route phases and map factories in `Bat.cpp` and `QuikSave.cpp`; a lift or jump route exposing Abe to a bat is needed to verify damage impact. [Paramonian shaft evidence](<../../../build/playtests/campaign-temples/air-probes-retry/2019-01-05>) / [Scrabanian standing evidence](<../../../build/playtests/campaign-temples/evidence/2023-05-02/attempt-1>) / [Matched captures](<../../../build/playtests/campaign-temples/bat-differences.png>)


### Scrabania moving-mine track retest

Both lever-controlled mines in Scrabania path 2, camera 6 continue along their tracks after F6. Start on the right of the lever at (2645, 1758) facing left, pull with Ctrl at pumps 22 through 29, F5 at pump 37 and F6 at pump 56. Both mines have already moved in the uninterrupted prefix. At matched frame 31 (control pump 40, restore pump 62), the left mine is identical and the right mine differs by about 0.012 world units. At frame 115 both mines are still moving and the right mine difference is about 0.012 units. Both arms retain full Abe health. Captures differ, with no verified gameplay impact. A left-side trial released the mines but Abe died before F5 and no rewind occurred. This comparison covers switch 41 and the track motion after the local lever, with the password route outside this case. [Scenario](<../../../build/playtests/campaign-temples/active-scrabania-mines-right/scenario.json>) / [Outcome](<../../../build/playtests/campaign-temples/active-scrabania-mines-right/result.json>) / [Traces](<../../../build/playtests/campaign-temples/active-scrabania-mines-right/observations.json>) / [Matched captures](<../../../build/playtests/campaign-temples/active-scrabania-mines-right/screens.png>)

## Zulag follow-up

### ZULAG-QLOAD-01 | Electric arc and flicker phase change on F6

On Zulag 1 screen 2025/18/10, start from fixture position (717, 317), leave Abe idle, press F5 at pump 43 and F6 at 63. The two F5-only controls have one type 46 possession flicker from aligned frame 37 through 43. Both restored arms have zero. Type 93 particles are 4 in the controls and 1 in the restores at frame 37, with mismatches through frame 46. At frame 40 the reloaded capture contains a large blue electric arc at the left edge and the character on the upper platform has a different glow color. The control in the same frame has neither appearance. This establishes a visible regression. Damage, collision and the individual source of every particle remain unverified.

The authored camera has two adjacent electric-wall placements at X 278-303. GUID 120D051C starts on and uses switch 84. GUID 120D0654 starts off and uses switch 155. It also has half-scale ring Mudokon GUID 120D04CC. Compare restore-time regeneration of the electric-wall and ring/possession effects, and log frame-local RNG, wall switches and active particle identities to separate the source of the arc from the lost flicker.

[Scenario](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-18-10/attempt-1/scenario.json>) · [Fixture](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-18-10/attempt-1/fixture.json>) · [Observations](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-18-10/attempt-1/observations.json>) · [Control frame 40](<../../../build/playtests/campaign-zulags/figures/2025-18-10-fresh-a.png>) · [Restored frame 40](<../../../build/playtests/campaign-zulags/figures/2025-18-10-reload-a.png>)

### ZULAG-QLOAD-02 | Portal-camera dove population changes

In Zulag 1 screen 2025/16/1, start from (741, 314), leave Abe idle and use F5 at pump 43 and F6 at 63. Both controls have six type 22 doves and both restores have five from world frame 43 to the end of observation at frame 72. The room has an authored bird portal. Doorway, portal activation and Mudokon rescue consequences were not measured. The frame 58 images also show the birds at different positions. Check the portal's dove construction and reconstructed RNG/timing in the camera factory before changing serialization.

Zulag 2 screen 2025/2/3 has the same six-to-five transition beginning at frame 92 after the common probe pulled switch 25 in both arms, with a N-to-N+1 type-zero change even earlier, at frame 89. Treat the unidentified object count as a correlated lead until there is class-level evidence.

[Zulag 1 scenario](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-16-01/attempt-1/scenario.json>) · [Zulag 1 observations](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-16-01/attempt-1/observations.json>) · [Control frame 58](<../../../build/playtests/campaign-zulags/figures/2025-16-01-fresh-a.png>) · [Restored frame 58](<../../../build/playtests/campaign-zulags/figures/2025-16-01-reload-a.png>) · [Switch-25 observations](<../../../build/playtests/campaign-zulags/active-2/zulag2-lift-lever-switch25/audit/observations.json>)

### Route and lift outcomes

The ordinary Up probes reached 2025/18/4 from 19/1, 2025/1/1 from 1/4, and 2025/13/5 from 1/5. F5 and F6 in those destinations preserved the expected live Abe and camera at the aligned frame. The exit also remained usable when saving on the approach side and pressing Up after F6. The separate check asserted live Abe at 2025/13/5 at offset 75 in all four arms.

Switch 25 was activated after the matched anchor in screen 2025/2/3. Abe entered lever motion 101 at offset 7, and runtime type 51 lift 26 moved from Y 617 to 621 at offset 21 in all four arms. It reached Y 707 in all runs. The switch-32 probe in screen 2025/3/3 entered lever motion at offset 7. Its linked lift 33 is in screen 2025/3/4, so lift travel was outside that observation.

[Exit after F6 result](<../../../build/playtests/campaign-zulags/active-2/zulag2-use-exit-after-f6/result.json>) · [Switch-25 result](<../../../build/playtests/campaign-zulags/active-2/zulag2-lift-lever-switch25/result.json>) · [Switch-32 result](<../../../build/playtests/campaign-zulags/active-2/zulag2-lift-lever-switch32/result.json>)

Interpreting the first mid-motion attempt requires care. At F5 pump 68 Abe was using the lever (motion 101). At F6 pump 90 Abe was in death motion 95. This attempt did not establish a rewind. The retry uses F5 pump 73 and F6 pump 82, when Abe is idle and lift 26 is moving.

The idle-Abe retry completed with a confirmed rewind at pump 83. All four runs had lift Y 657 at matched world frame 67, reached its stop at Y 707 on frame 80, and recorded Abe's first zero-health sample at frame 79. The lift travel and first death timing matched. Repeatable Mudokon floor history, render and dove differences remain in the linked evidence.

[Mid-motion retry scenario](<../../../build/playtests/campaign-zulags/active-2/zulag2-lift26-idle-abe-mid-motion/scenario.json>) · [Result](<../../../build/playtests/campaign-zulags/active-2/zulag2-lift26-idle-abe-mid-motion/result.json>) · [Observations](<../../../build/playtests/campaign-zulags/active-2/zulag2-lift26-idle-abe-mid-motion/observations.json>)


## Door and mechanism probes

- **zulag1 entrance door** (differences). [[0, 71]] [Result](<../../../build/playtests/campaign-zulags/active-2/zulag1-entrance-door/result.json>). [Observations](<../../../build/playtests/campaign-zulags/active-2/zulag1-entrance-door/audit/observations.json>).
- **zulag2 entry door** (differences). [[0, 71]] [Result](<../../../build/playtests/campaign-zulags/active-2/zulag2-entry-door/result.json>). [Observations](<../../../build/playtests/campaign-zulags/active-2/zulag2-entry-door/audit/observations.json>).
- **zulag2 exit into zulag3** (differences). [[0, 73]] [Result](<../../../build/playtests/campaign-zulags/active-2/zulag2-exit-into-zulag3/result.json>). [Observations](<../../../build/playtests/campaign-zulags/active-2/zulag2-exit-into-zulag3/audit/observations.json>).
- **zulag2 lift lever switch25** (differences).  [Result](<../../../build/playtests/campaign-zulags/active-2/zulag2-lift-lever-switch25/result.json>). [Observations](<../../../build/playtests/campaign-zulags/active-2/zulag2-lift-lever-switch25/audit/observations.json>).
- **zulag2 lift lever switch32** (differences).  [Result](<../../../build/playtests/campaign-zulags/active-2/zulag2-lift-lever-switch32/result.json>). [Observations](<../../../build/playtests/campaign-zulags/active-2/zulag2-lift-lever-switch32/audit/observations.json>).
- **zulag2 lift26 idle abe mid motion** (differences).  [Result](<../../../build/playtests/campaign-zulags/active-2/zulag2-lift26-idle-abe-mid-motion/result.json>). [Observations](<../../../build/playtests/campaign-zulags/active-2/zulag2-lift26-idle-abe-mid-motion/observations.json>).
- **zulag2 lift26 save in motion** (incomplete). ScenarioError('no F6 rewind observed after pump 90') [Result](<../../../build/playtests/campaign-zulags/active-2/zulag2-lift26-save-in-motion/result.json>).
- **zulag2 use exit after f6** (differences).  [Result](<../../../build/playtests/campaign-zulags/active-2/zulag2-use-exit-after-f6/result.json>). [Observations](<../../../build/playtests/campaign-zulags/active-2/zulag2-use-exit-after-f6/observations.json>).

## Remaining interaction coverage

Idle traces leave lift rider attachment, switch and door state across backtracking, countdown expiry, Slig possession, portal rescue and checkpoint recovery unverified. The staged asset seed and binary hashes are in the camera census.

[Machine-readable camera census](<../../../build/playtests/campaign-zulags/run-2/coverage.json>)

## Coverage

| Area | Numbered cameras | Cases recorded | Paired comparisons | Fully matched |
|---|---:|---:|---:|---:|
| RuptureFarms | 49 | 49 | 49 | 2 |
| Stockyards and Free-fire Zone | 69 | 69 | 69 | 5 |
| Monsaic Lines | 45 | 45 | 45 | 23 |
| Paramonia and Scrabania | 256 | 256 | 256 | 92 |
| Zulag 1 and Zulag 2 | 72 | 72 | 72 | 14 |

## Route and mechanism cases

- New Game ordinary-rupturefarms-gate-v3 camera 1, differences. [Inputs and observations](<../../../build/playtests/campaign-real-opening-v2/ordinary-rupturefarms-gate-v3/1>)
- New Game ordinary-rupturefarms-gate-v3 camera 2, differences. [Inputs and observations](<../../../build/playtests/campaign-real-opening-v2/ordinary-rupturefarms-gate-v3/2>)
- New Game ordinary-rupturefarms-gate-v3 camera 9, incomplete. [Inputs and observations](<../../../build/playtests/campaign-real-opening-v2/ordinary-rupturefarms-gate-v3/9>)
- New Game ordinary-rupturefarms-gate-v3 camera 10, differences. [Inputs and observations](<../../../build/playtests/campaign-real-opening-v2/ordinary-rupturefarms-gate-v3/10>)
- New Game ordinary-rupturefarms-gate-v3 camera 3, differences. [Inputs and observations](<../../../build/playtests/campaign-real-opening-v2/ordinary-rupturefarms-gate-v3/3>)
- New Game ordinary-rupturefarms-gate-v3 camera 4, differences. [Inputs and observations](<../../../build/playtests/campaign-real-opening-v2/ordinary-rupturefarms-gate-v3/4>)
- New Game ordinary-rupturefarms-gate-v3 camera 5, differences. [Inputs and observations](<../../../build/playtests/campaign-real-opening-v2/ordinary-rupturefarms-gate-v3/5>)
- New Game rescue-first-secret-attempt-v2 camera 15, differences. [Inputs and observations](<../../../build/playtests/campaign-real-opening-v2/rescue-first-secret-attempt-v2/15>)
- New Game ordinary-rupturefarms-gate-v3 camera 9, differences. [Inputs and observations](<../../../build/playtests/campaign-real-opening-v3/ordinary-rupturefarms-gate-v3/9>)
- lever-before-pull, differences. [Inputs and observations](<../../../build/playtests/campaign-opening-active/lever-before-pull>)
- lever-during-pull, differences. [Inputs and observations](<../../../build/playtests/campaign-opening-active/lever-during-pull>)
- lever-after-pull, differences. [Inputs and observations](<../../../build/playtests/campaign-opening-active/lever-after-pull>)
- 2016-15-19 airborne start, incomplete. [Inputs and observations](<../../../build/playtests/campaign-opening-air/evidence/2016-15-19/ending-art>)
- 2016-15-20 airborne start, incomplete. [Inputs and observations](<../../../build/playtests/campaign-opening-air/evidence/2016-15-20/ending-art>)
- 2017-01-17 airborne start, incomplete. [Inputs and observations](<../../../build/playtests/campaign-opening-air/evidence/2017-01-17/ending-art>)
- 2017-01-18 airborne start, incomplete. [Inputs and observations](<../../../build/playtests/campaign-opening-air/evidence/2017-01-18/ending-art>)
- 2017-01-19 airborne start, incomplete. [Inputs and observations](<../../../build/playtests/campaign-opening-air/evidence/2017-01-19/ending-art>)
- 2017-01-20 airborne start, incomplete. [Inputs and observations](<../../../build/playtests/campaign-opening-air/evidence/2017-01-20/ending-art>)
- 2017-01-21 airborne start, incomplete. [Inputs and observations](<../../../build/playtests/campaign-opening-air/evidence/2017-01-21/ending-art>)
- 2017-02-11 airborne start, incomplete. [Inputs and observations](<../../../build/playtests/campaign-opening-air/evidence/2017-02-11/ending-art>)
- 2017-02-12 airborne start, incomplete. [Inputs and observations](<../../../build/playtests/campaign-opening-air/evidence/2017-02-12/ending-art>)
- 2017-02-13 airborne start, incomplete. [Inputs and observations](<../../../build/playtests/campaign-opening-air/evidence/2017-02-13/ending-art>)
- 2017-03-03 airborne start, incomplete. [Inputs and observations](<../../../build/playtests/campaign-opening-air/evidence/2017-03-03/ending-art>)
- 2017-06-08 airborne start, incomplete. [Inputs and observations](<../../../build/playtests/campaign-opening-air/evidence/2017-06-08/ending-art>)
- 2017-06-09 airborne start, incomplete. [Inputs and observations](<../../../build/playtests/campaign-opening-air/evidence/2017-06-09/ending-art>)
- chime-lock-chant-and-strike, differences. [Inputs and observations](<../../../build/playtests/campaign-monsaic/active/chime-lock-chant-and-strike>)
- chime-lock-after-chant, differences. [Inputs and observations](<../../../build/playtests/campaign-monsaic/active/chime-lock-after-chant>)
- sling-mudokon-greeting, differences. [Inputs and observations](<../../../build/playtests/campaign-monsaic/active/sling-mudokon-greeting>)
- mine room death and manual retry from New Game, differences. [Inputs and observations](<../../../build/playtests/campaign-opening-mine/mine-retry>)
- F6 after activating the next Sacred Stone, then Restart Path, differences. [Inputs and observations](<../../../build/playtests/campaign-opening-checkpoint/restart-path>)

## Repair leads and unresolved cases

The values below show the first occurrence per field. The case JSON retains the full comparison. Frame numbers come from the recorded world frame when available. Pumps are the anchor pump plus the offset. The alive sample contains x, y, last floor y, current motion, next motion, previous motion and health, with positions and health in 16.16 fixed point.

### New Game ordinary-rupturefarms-gate-v3 camera 1 (2016/15/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-real-opening-v2/ordinary-rupturefarms-gate-v3/1>)

Anchor frame 474. Control pump 492, restored pump 518, rewind pump 513.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 474. Controls and restores `[12,12]` vs `[15,15]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### New Game ordinary-rupturefarms-gate-v3 camera 9 (2016/15/9)

Incomplete. [Scenario, fixture and recordings](<../../../build/playtests/campaign-real-opening-v2/ordinary-rupturefarms-gate-v3/9>)

unexpected rewind at pump 1024 to frame 960; F5 was at pump 1000, frame 952


### New Game ordinary-rupturefarms-gate-v3 camera 3 (2016/15/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-real-opening-v2/ordinary-rupturefarms-gate-v3/3>)

Anchor frame 1691. Control pump 1769, restored pump 1795, rewind pump 1790.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 1691. Controls and restores `[12,12]` vs `[15,15]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### New Game ordinary-rupturefarms-gate-v3 camera 4 (2016/15/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-real-opening-v2/ordinary-rupturefarms-gate-v3/4>)

Anchor frame 1958. Control pump 2051, restored pump 2070, rewind pump 2065.

- Repeatable difference in `eMine_57` (`alive.57`) at offset 0, world frame 1958. Controls and restores Full arrays in the case results and observations..
- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 1958. Controls and restores `[[[431489024,20707328,20707328,16,-1,0,65536]],[[431489024,20707328,20707328,16,-1,0,65536]]]` vs `[[[431489024,20707328,20643840,16,-1,0,65536]],[[431489024,20707328,20643840,16,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 1958. Controls and restores `[14,14]` vs `[15,15]`.
- Repeatable difference in `eMine_57` (`count.57`) at offset 0, world frame 1958. Controls and restores `[7,7]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 27. Compare retained BMPs.

### New Game ordinary-rupturefarms-gate-v3 camera 5 (2016/15/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-real-opening-v2/ordinary-rupturefarms-gate-v3/5>)

Anchor frame 2166. Control pump 2274, restored pump 2300, rewind pump 2295.

- Repeatable difference in `eMine_57` (`alive.57`) at offset 0, world frame 2166. Controls and restores Full arrays in the case results and observations..
- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 2166. Controls and restores `[[[501874688,20510720,20510720,16,-1,0,65536]],[[501874688,20510720,20510720,16,-1,0,65536]]]` vs `[[[501874688,20510720,20447232,16,-1,0,65536]],[[501874688,20510720,20447232,16,-1,0,65536]]]`.
- Repeatable difference in `eMine_57` (`count.57`) at offset 0, world frame 2166. Controls and restores `[7,7]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### New Game rescue-first-secret-attempt-v2 camera 15 (2016/15/15)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-real-opening-v2/rescue-first-secret-attempt-v2/15>)

Anchor frame 624. Control pump 652, restored pump 678, rewind pump 673.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 624. Controls and restores `[[[97583104,52295680,52295680,22,-1,0,65536],[105775104,52297728,52297728,23,-1,0,65536]],[[97583104,52295680,52295680,22,-1,0,65536],[105775104,52297728,52297728,23,-1,0,65536]]]` vs `[[[97583104,52295680,52232192,22,-1,0,65536],[105775104,52297728,52297728,23,-1,0,65536]],[[97583104,52295680,52232192,22,-1,0,65536],[105775104,52297728,52297728,23,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 624. Controls and restores `[13,13]` vs `[20,20]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### lever-before-pull (2016/15/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening-active/lever-before-pull>)

Anchor frame 37. Control pump 46, restored pump 80, rewind pump 75.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[431489024,20707328,20707328,16,-1,0,65536]],[[431489024,20707328,20707328,16,-1,0,65536]]]` vs `[[[431489024,20707328,20643840,16,-1,0,65536]],[[431489024,20707328,20643840,16,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[12,12]` vs `[14,14]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 2. Compare retained BMPs.

### lever-during-pull (2016/15/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening-active/lever-during-pull>)

Anchor frame 48. Control pump 57, restored pump 91, rewind pump 86.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 48. Controls and restores `[[[431489024,20707328,20707328,19,-1,0,65536]],[[431489024,20707328,20707328,19,-1,0,65536]]]` vs `[[[431489024,20707328,20643840,19,-1,0,65536]],[[431489024,20707328,20643840,19,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 48. Controls and restores `[12,12]` vs `[15,15]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 48. Controls and restores `[1,1]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 2. Compare retained BMPs.

### lever-after-pull (2016/15/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening-active/lever-after-pull>)

Anchor frame 79. Control pump 88, restored pump 122, rewind pump 117.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 79. Controls and restores `[[[431489024,20707328,20707328,19,-1,0,65536]],[[431489024,20707328,20707328,19,-1,0,65536]]]` vs `[[[431489024,20707328,20643840,19,-1,0,65536]],[[431489024,20707328,20643840,19,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 79. Controls and restores `[11,11]` vs `[14,14]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 79. Controls and restores `[1,1]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 2. Compare retained BMPs.

### 2016-15-19 airborne start (2016/15/19)

Incomplete. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening-air/evidence/2016-15-19/ending-art>)

ScenarioError('unexpected rewind at pump 37 to frame 26; F5 was at pump 15, frame 6')


### 2016-15-20 airborne start (2016/15/20)

Incomplete. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening-air/evidence/2016-15-20/ending-art>)

ScenarioError('unexpected rewind at pump 37 to frame 26; F5 was at pump 15, frame 6')


### 2017-01-17 airborne start (2017/1/17)

Incomplete. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening-air/evidence/2017-01-17/ending-art>)

ScenarioError('unexpected rewind at pump 37 to frame 26; F5 was at pump 15, frame 6')


### 2017-01-18 airborne start (2017/1/18)

Incomplete. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening-air/evidence/2017-01-18/ending-art>)

ScenarioError('unexpected rewind at pump 37 to frame 26; F5 was at pump 15, frame 6')


### 2017-01-19 airborne start (2017/1/19)

Incomplete. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening-air/evidence/2017-01-19/ending-art>)

ScenarioError('unexpected rewind at pump 37 to frame 26; F5 was at pump 15, frame 6')


### 2017-01-20 airborne start (2017/1/20)

Incomplete. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening-air/evidence/2017-01-20/ending-art>)

ScenarioError('unexpected rewind at pump 37 to frame 26; F5 was at pump 15, frame 6')


### 2017-01-21 airborne start (2017/1/21)

Incomplete. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening-air/evidence/2017-01-21/ending-art>)

ScenarioError('unexpected rewind at pump 37 to frame 26; F5 was at pump 15, frame 6')


### 2017-02-11 airborne start (2017/2/11)

Incomplete. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening-air/evidence/2017-02-11/ending-art>)

ScenarioError('unexpected rewind at pump 37 to frame 26; F5 was at pump 15, frame 6')


### 2017-02-12 airborne start (2017/2/12)

Incomplete. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening-air/evidence/2017-02-12/ending-art>)

ScenarioError('unexpected rewind at pump 37 to frame 26; F5 was at pump 15, frame 6')


### 2017-02-13 airborne start (2017/2/13)

Incomplete. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening-air/evidence/2017-02-13/ending-art>)

ScenarioError('unexpected rewind at pump 37 to frame 26; F5 was at pump 15, frame 6')


### 2017-03-03 airborne start (2017/3/3)

Incomplete. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening-air/evidence/2017-03-03/ending-art>)

ScenarioError('unexpected rewind at pump 37 to frame 26; F5 was at pump 15, frame 6')


### 2017-06-08 airborne start (2017/6/8)

Incomplete. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening-air/evidence/2017-06-08/ending-art>)

ScenarioError('unexpected rewind at pump 37 to frame 26; F5 was at pump 15, frame 6')


### 2017-06-09 airborne start (2017/6/9)

Incomplete. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening-air/evidence/2017-06-09/ending-art>)

ScenarioError('unexpected rewind at pump 37 to frame 26; F5 was at pump 15, frame 6')


### chime-lock-chant-and-strike (2017/2/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-monsaic/active/chime-lock-chant-and-strike>)

Anchor frame 37. Control pump 46, restored pump 80, rewind pump 75.

- Repeatable difference in `eChimeLock_14` (`alive.14`) at offset 0, world frame 37. Controls and restores `[[[238154032,12624293,0,0,0,0,65536]],[[238154032,12624293,0,0,0,0,65536]]]` vs `[[[237899472,12656036,0,0,0,0,65536],[238154032,12624293,0,0,0,0,65536]],[[237899472,12656036,0,0,0,0,65536],[238154032,12624293,0,0,0,0,65536]]]`.
- Repeatable difference in `eBells_13` (`count.13`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[6,6]`.
- Repeatable difference in `eChimeLock_14` (`count.14`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[2,2]`.
- Assertion failed at offset 0. Authored actor count remains stable, `count.13`, expected `3`, observed `[3,3,6,6]` in control/control/restore/restore order.
- Assertion failed at offset 0. Authored actor count remains stable, `count.14`, expected `1`, observed `[1,1,2,2]` in control/control/restore/restore order.
- Pixel digest differences begin at capture offset 0. Compare retained BMPs.

### chime-lock-after-chant (2017/2/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-monsaic/active/chime-lock-after-chant>)

Anchor frame 160. Control pump 169, restored pump 203, rewind pump 198.

- Repeatable difference in `eChimeLock_14` (`alive.14`) at offset 0, world frame 160. Controls and restores `[[[238002267,12861392,0,0,0,0,65536]],[[238002267,12861392,0,0,0,0,65536]]]` vs `[[[237899472,12656036,0,0,0,0,65536],[238002267,12861392,0,0,0,0,65536]],[[237899472,12656036,0,0,0,0,65536],[238002267,12861392,0,0,0,0,65536]]]`.
- Repeatable difference in `eAbe_43` (`alive.43`) at offset 0, world frame 160. Controls and restores `[[[234160128,19202048,19202048,150,0,0,65536]],[[234160128,19202048,19202048,150,0,0,65536]]]` vs `[[[234160128,19202048,19202048,151,0,0,65536]],[[234160128,19202048,19202048,151,0,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 160. Controls and restores `[5,5]` vs `[4,4]`.
- Repeatable difference in `eBells_13` (`count.13`) at offset 0, world frame 160. Controls and restores `[3,3]` vs `[6,6]`.
- Repeatable difference in `eChimeLock_14` (`count.14`) at offset 0, world frame 160. Controls and restores `[1,1]` vs `[2,2]`.
- Repeatable difference in `ePossessionFlicker_46` (`count.46`) at offset 0, world frame 160. Controls and restores `[1,1]` vs `[0,0]`.
- Repeatable difference in `eZapSpark_15` (`count.15`) at offset 14, world frame 174. Controls and restores `[4,4]` vs `[0,0]`.
- Repeatable difference in `eScreenWave_83` (`count.83`) at offset 14, world frame 174. Controls and restores `[1,1]` vs `[0,0]`.
- Repeatable difference in `abe.x_fp` (`abe.x_fp`) at offset 25, world frame 185. Controls and restores `[234160128,234160128]` vs `[233439232,233439232]`.
- Assertion failed at offset 0. Authored actor count remains stable, `count.13`, expected `3`, observed `[3,3,6,6]` in control/control/restore/restore order.
- Assertion failed at offset 0. Authored actor count remains stable, `count.14`, expected `1`, observed `[1,1,2,2]` in control/control/restore/restore order.
- Pixel digest differences begin at capture offset 0. Compare retained BMPs.

### sling-mudokon-greeting (2017/1/9)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-monsaic/active/sling-mudokon-greeting>)

Anchor frame 37. Control pump 46, restored pump 80, rewind pump 75.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores Full arrays in the case results and observations..
- Repeatable difference in `SlingMud_90` (`alive.90`) at offset 0, world frame 37. Controls and restores `[[[425586688,49606656,0,0,0,0,65536]],[[425586688,49606656,0,0,0,0,65536]]]` vs `[[[425586688,49606656,0,0,0,0,65536],[425586688,49606656,0,0,0,0,65536]],[[425586688,49606656,0,0,0,0,65536],[425586688,49606656,0,0,0,0,65536]]]`.
- Repeatable difference in `SlingMud_90` (`count.90`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[2,2]`.
- Repeatable difference in `eParticle_93` (`count.93`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[0,0]`.
- Repeatable difference in `eFlash_81` (`count.81`) at offset 11, world frame 48. Controls and restores `[0,0]` vs `[1,1]`.
- Assertion failed at offset 0. Authored actor count remains stable, `count.90`, expected `1`, observed `[1,1,2,2]` in control/control/restore/restore order.
- Pixel digest differences begin at capture offset 0. Compare retained BMPs.

### mine room death and manual retry from New Game (2016/15/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening-mine/mine-retry>)

Anchor frame 1895. Control pump 1973, restored pump 2006, rewind pump 2001.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 1895. Controls and restores `[11,11]` vs `[15,15]`.
- Repeatable difference in `eDove_22` (`count.22`) at offset 131, world frame 2026. Controls and restores `[4,4]` vs `[5,5]`.
- Repeatable difference in `eDeathBird_38` (`count.38`) at offset 131, world frame 2026. Controls and restores `[5,5]` vs `[4,4]`.
- Pixel digest differences begin at capture offset 0. Compare retained BMPs.

### F6 after activating the next Sacred Stone, then Restart Path (2016/15/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening-checkpoint/restart-path>)

Anchor frame 1895. Control pump 1973, restored pump 2186, rewind pump 2181.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 1895. Controls and restores `[11,11]` vs `[15,15]`.
- Pixel digest differences begin at capture offset 0. Compare retained BMPs.

### 2016-15-01 (2016/15/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-15-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[11,11]` vs `[14,14]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-15-03 (2016/15/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-15-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[11,11]` vs `[14,14]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-15-04 (2016/15/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-15-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[431489024,20707328,20707328,16,-1,0,65536]],[[431489024,20707328,20707328,16,-1,0,65536]]]` vs `[[[431489024,20707328,20643840,16,-1,0,65536]],[[431489024,20707328,20643840,16,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[12,12]` vs `[14,14]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-15-05 (2016/15/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-15-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[501874688,20510720,20510720,16,-1,0,65536]],[[501874688,20510720,20510720,16,-1,0,65536]]]` vs `[[[501874688,20510720,20447232,16,-1,0,65536]],[[501874688,20510720,20447232,16,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-15-07 (2016/15/7)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-15-07/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-15-11 (2016/15/11)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-15-11/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[356188160,52033536,52033536,23,-1,0,65536],[357826560,52033536,52033536,22,-1,0,65536]],[[356188160,52033536,52033536,23,-1,0,65536],[357826560,52033536,52033536,22,-1,0,65536]]]` vs `[[[356188160,52033536,51970048,23,-1,0,65536],[357826560,52033536,51970048,22,-1,0,65536]],[[356188160,52033536,51970048,23,-1,0,65536],[357826560,52033536,51970048,22,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[16,16]` vs `[23,23]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-15-12 (2016/15/12)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-15-12/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[18,18]` vs `[24,24]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-15-13 (2016/15/13)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-15-13/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[15,15]` vs `[20,20]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-15-14 (2016/15/14)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-15-14/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[555876352,83490816,83490816,23,-1,0,65536]],[[555876352,83490816,83490816,23,-1,0,65536]]]` vs `[[[555876352,83490816,83427328,23,-1,0,65536]],[[555876352,83490816,83427328,23,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[18,18]` vs `[24,24]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-15-15 (2016/15/15)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-15-15/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[97583104,52295680,52295680,22,-1,0,65536],[105775104,52297728,52297728,23,-1,0,65536]],[[97583104,52295680,52295680,22,-1,0,65536],[105775104,52297728,52297728,23,-1,0,65536]]]` vs `[[[97583104,52295680,52232192,22,-1,0,65536],[105775104,52297728,52297728,23,-1,0,65536]],[[97583104,52295680,52232192,22,-1,0,65536],[105775104,52297728,52297728,23,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[15,15]` vs `[21,21]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-15-16 (2016/15/16)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-15-16/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[89391104,83750912,83750912,23,-1,0,65536]],[[89391104,83750912,83750912,23,-1,0,65536]]]` vs `[[[89391104,83750912,83689472,23,-1,0,65536]],[[89391104,83750912,83689472,23,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[11,11]` vs `[17,17]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-15-17 (2016/15/17)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-15-17/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[16,16]` vs `[20,20]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[4,4]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-15-18 (2016/15/18)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-15-18/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[424935424,83621888,83621888,22,-1,0,65536],[431489024,83621888,83621888,23,-1,0,65536]],[[424935424,83621888,83621888,22,-1,0,65536],[431489024,83621888,83621888,23,-1,0,65536]]]` vs `[[[424935424,83621888,83558400,22,-1,0,65536],[431489024,83621888,83558400,23,-1,0,65536]],[[424935424,83621888,83558400,22,-1,0,65536],[431489024,83621888,83558400,23,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[10,10]` vs `[13,13]`.
- Repeatable difference in `eSlig_88` (`alive.88`) at offset 14, world frame 51. Controls and restores `[[[426573824,76937216,0,0,0,0,65536]],[[426573824,76937216,0,0,0,0,65536]]]` vs `[[[426573824,76937216,0,5,-1,0,65536]],[[426573824,76937216,0,5,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-16-01 (2016/16/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-16-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[27197440,20576256,20576256,23,-1,0,65536]],[[27197440,20576256,20576256,23,-1,0,65536]]]` vs `[[[27197440,20576256,20512768,23,-1,0,65536]],[[27197440,20576256,20512768,23,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 21. Compare retained BMPs.

### 2016-16-04 (2016/16/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-16-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[91029504,20969472,20969472,23,-1,0,65536]],[[91029504,20969472,20969472,23,-1,0,65536]]]` vs `[[[91029504,20969472,20905984,23,-1,0,65536]],[[91029504,20969472,20905984,23,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-16-07 (2016/16/7)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-16-07/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[4,4]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-16-09 (2016/16/9)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-16-09/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[233439232,52097024,52097024,23,-1,0,65536]],[[233439232,52097024,52097024,23,-1,0,65536]]]` vs `[[[233439232,52097024,52035584,23,-1,0,65536]],[[233439232,52097024,52035584,23,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[12,12]` vs `[16,16]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-16-10 (2016/16/10)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-16-10/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[223608832,83619840,83619840,23,-1,0,65536],[230162432,83621888,83621888,22,-1,0,65536]],[[223608832,83619840,83619840,23,-1,0,65536],[230162432,83621888,83621888,22,-1,0,65536]]]` vs `[[[223608832,83619840,83558400,23,-1,0,65536],[230162432,83621888,83558400,22,-1,0,65536]],[[223608832,83619840,83558400,23,-1,0,65536],[230162432,83621888,83558400,22,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[10,10]` vs `[13,13]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-18-03 (2016/18/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-18-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 33, world frame 70. Controls and restores `[18,18]` vs `[17,17]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-18-05 (2016/18/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-18-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[428212224,20639744,20639744,16,-1,0,65536],[434765824,20639744,20639744,22,-1,0,65536]],[[428212224,20639744,20639744,16,-1,0,65536],[434765824,20639744,20639744,22,-1,0,65536]]]` vs `[[[428212224,20639744,20578304,16,-1,0,65536],[434765824,20639744,20578304,22,-1,0,65536]],[[428212224,20639744,20578304,16,-1,0,65536],[434765824,20639744,20578304,22,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-18-06 (2016/18/6)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-18-06/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[490405888,20578304,20578304,23,-1,0,65536],[505151488,20576256,20576256,22,-1,0,65536]],[[490405888,20578304,20578304,23,-1,0,65536],[505151488,20576256,20576256,22,-1,0,65536]]]` vs `[[[490405888,20578304,20578304,23,-1,0,65536],[505151488,20576256,20512768,22,-1,0,65536]],[[490405888,20578304,20578304,23,-1,0,65536],[505151488,20576256,20512768,22,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-18-10 (2016/18/10)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-18-10/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[25522632,15464448,0,2,0,0,65536]],[[25522632,15464448,0,2,0,0,65536]]]` vs `[[[25522404,15464448,0,2,0,0,65536]],[[25522404,15464448,0,2,0,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-18-11 (2016/18/11)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-18-11/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[230162432,20705280,20705280,23,-1,0,65536]],[[230162432,20705280,20705280,23,-1,0,65536]]]` vs `[[[230162432,20705280,20643840,23,-1,0,65536]],[[230162432,20705280,20643840,23,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-20-03 (2016/20/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-20-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[11,11]` vs `[17,17]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-20-04 (2016/20/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-20-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[9,9]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-20-05 (2016/20/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-20-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[11,11]` vs `[12,12]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2016-20-06 (2016/20/6)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-opening/evidence/2016-20-06/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores Full arrays in the case results and observations..

### 2017-01-02 (2017/1/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-monsaic/evidence/2017-01-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `SlingMud_90` (`alive.90`) at offset 0, world frame 37. Controls and restores `[[[631894016,52097024,0,0,0,0,65536]],[[631894016,52097024,0,0,0,0,65536]]]` vs `[[[631894016,52097024,0,0,0,0,65536],[631894016,52097024,0,0,0,0,65536]],[[631894016,52097024,0,0,0,0,65536],[631894016,52097024,0,0,0,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[10,10]`.
- Repeatable difference in `SlingMud_90` (`count.90`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[2,2]`.
- Repeatable difference in `eParticle_93` (`count.93`) at offset 8, world frame 45. Controls and restores `[0,0]` vs `[1,1]`.
- Repeatable difference in `eFlash_81` (`count.81`) at offset 11, world frame 48. Controls and restores `[0,0]` vs `[1,1]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2017-01-03 (2017/1/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-monsaic/evidence/2017-01-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[11,11]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2017-01-09 (2017/1/9)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-monsaic/evidence/2017-01-09/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores Full arrays in the case results and observations..
- Repeatable difference in `SlingMud_90` (`alive.90`) at offset 0, world frame 37. Controls and restores `[[[425586688,49606656,0,0,0,0,65536]],[[425586688,49606656,0,0,0,0,65536]]]` vs `[[[425586688,49606656,0,0,0,0,65536],[425586688,49606656,0,0,0,0,65536]],[[425586688,49606656,0,0,0,0,65536],[425586688,49606656,0,0,0,0,65536]]]`.
- Repeatable difference in `SlingMud_90` (`count.90`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[2,2]`.
- Repeatable difference in `eParticle_93` (`count.93`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[0,0]`.
- Repeatable difference in `eFlash_81` (`count.81`) at offset 11, world frame 48. Controls and restores `[0,0]` vs `[1,1]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2017-01-11 (2017/1/11)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-monsaic/evidence/2017-01-11/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `SlingMud_90` (`alive.90`) at offset 0, world frame 37. Controls and restores `[[[355334144,20969472,0,0,0,0,65536]],[[355334144,20969472,0,0,0,0,65536]]]` vs `[[[355334144,20969472,0,0,0,0,65536],[355334144,20969472,0,0,0,0,65536]],[[355334144,20969472,0,0,0,0,65536],[355334144,20969472,0,0,0,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[2,2]`.
- Repeatable difference in `SlingMud_90` (`count.90`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[2,2]`.
- Repeatable difference in `eParticle_93` (`count.93`) at offset 8, world frame 45. Controls and restores `[0,0]` vs `[1,1]`.
- Repeatable difference in `eFlash_81` (`count.81`) at offset 11, world frame 48. Controls and restores `[0,0]` vs `[1,1]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2017-01-16 (2017/1/16)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-monsaic/evidence/2017-01-16/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[3,3]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2017-02-03 (2017/2/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-monsaic/evidence/2017-02-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eChimeLock_14` (`alive.14`) at offset 0, world frame 37. Controls and restores `[[[238154032,12624293,0,0,0,0,65536]],[[238154032,12624293,0,0,0,0,65536]]]` vs `[[[237899472,12656036,0,0,0,0,65536],[238154032,12624293,0,0,0,0,65536]],[[237899472,12656036,0,0,0,0,65536],[238154032,12624293,0,0,0,0,65536]]]`.
- Repeatable difference in `eBells_13` (`count.13`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[6,6]`.
- Repeatable difference in `eChimeLock_14` (`count.14`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[2,2]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2017-02-05 (2017/2/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-monsaic/evidence/2017-02-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[223805440,85258240,85258240,59,-1,0,65536]],[[223805440,85258240,85258240,59,-1,0,65536]]]` vs `[[[223805440,85258240,85196800,59,-1,0,65536]],[[223805440,85258240,85196800,59,-1,0,65536]]]`.
- Repeatable difference in `eParticle_93` (`count.93`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2017-02-07 (2017/2/7)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-monsaic/evidence/2017-02-07/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eParticle_93` (`count.93`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2017-02-09 (2017/2/9)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-monsaic/evidence/2017-02-09/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[4,4]` vs `[3,3]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2017-02-10 (2017/2/10)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-monsaic/evidence/2017-02-10/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores Full arrays in the case results and observations..
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[2,2]`.
- Repeatable difference in `eParticle_93` (`count.93`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2017-03-02 (2017/3/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-monsaic/evidence/2017-03-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `SlingMud_90` (`alive.90`) at offset 0, world frame 37. Controls and restores `[[[101318656,20774912,0,0,0,0,65536]],[[101318656,20774912,0,0,0,0,65536]]]` vs `[[[101318656,20774912,0,0,0,0,65536],[101318656,20774912,0,0,0,0,65536]],[[101318656,20774912,0,0,0,0,65536],[101318656,20774912,0,0,0,0,65536]]]`.
- Repeatable difference in `SlingMud_90` (`count.90`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[2,2]`.
- Repeatable difference in `eParticle_93` (`count.93`) at offset 8, world frame 45. Controls and restores `[0,0]` vs `[1,1]`.
- Repeatable difference in `eFlash_81` (`count.81`) at offset 11, world frame 48. Controls and restores `[0,0]` vs `[1,1]`.
- Pixel digest differences begin at capture offset 21. Compare retained BMPs.

### 2017-05-04 (2017/5/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-monsaic/evidence/2017-05-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores Full arrays in the case results and observations..
- Repeatable difference in `eParticle_93` (`count.93`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2017-06-06 (2017/6/6)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-monsaic/evidence/2017-06-06/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[4,4]` vs `[3,3]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2018-01-01 (2018/1/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2018-01-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[5,5]` vs `[4,4]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2018-01-03 (2018/1/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2018-01-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2018-02-04 (2018/2/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2018-02-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eHoney_47` (`count.47`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2018-05-01 (2018/5/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2018-05-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[5,5]` vs `[4,4]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2018-05-09 (2018/5/9)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2018-05-09/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[9,9]` vs `[12,12]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2018-05-10 (2018/5/10)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2018-05-10/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[12,12]` vs `[15,15]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2018-05-11 (2018/5/11)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2018-05-11/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[5,5]` vs `[8,8]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2018-06-03 (2018/6/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2018-06-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[7,7]` vs `[9,9]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2018-08-03 (2018/8/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2018-08-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[7,7]` vs `[9,9]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2018-08-04 (2018/8/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2018-08-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[5,5]` vs `[8,8]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2018-08-05 (2018/8/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2018-08-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[94488352,83816448,0,2,-1,0,65536],[95944704,77920256,0,0,-1,0,65536]],[[94488352,83816448,0,2,-1,0,65536],[95944704,77920256,0,0,-1,0,65536]]]` vs `[[[94488208,83816448,0,2,-1,0,65536],[95944704,77920256,0,0,-1,0,65536]],[[94488208,83816448,0,2,-1,0,65536],[95944704,77920256,0,0,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 21. Compare retained BMPs.

### 2018-09-01 (2018/9/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2018-09-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[40858056,20772864,0,2,-1,0,65536]],[[40858056,20772864,0,2,-1,0,65536]]]` vs `[[[40857828,20772864,0,2,-1,0,65536]],[[40857828,20772864,0,2,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[5,5]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2018-09-02 (2018/9/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2018-09-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[90927560,20770816,0,2,0,0,65536]],[[90927560,20770816,0,2,0,0,65536]]]` vs `[[[90927332,20770816,0,2,0,0,65536]],[[90927332,20770816,0,2,0,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[4,4]` vs `[3,3]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-01-02 (2019/1/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-01-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[7,7]` vs `[4,4]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-01-03 (2019/1/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-01-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlog_89` (`alive.89`) at offset 8, world frame 45. Controls and restores `[[[165543936,18348032,0,6,-1,0,65536]],[[165543936,18348032,0,6,-1,0,65536]]]` vs `[[[165543936,18348032,0,0,-1,0,65536]],[[165543936,18348032,0,0,-1,0,65536]]]`.
- Repeatable difference in `eSlig_88` (`alive.88`) at offset 29, world frame 66. Controls and restores `[[[169607168,18348032,0,5,-1,0,65536]],[[169607168,18348032,0,5,-1,0,65536]]]` vs `[[[169607168,18348032,0,0,0,0,65536]],[[169607168,18348032,0,0,0,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-01-07 (2019/1/7)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-01-07/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[7,7]` vs `[9,9]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-01-08 (2019/1/8)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-01-08/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[235259680,115343360,0,2,-1,0,65536]],[[235259680,115343360,0,2,-1,0,65536]]]` vs `[[[235259536,115343360,0,2,-1,0,65536]],[[235259536,115343360,0,2,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[11,11]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-01-09 (2019/1/9)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-01-09/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[234538792,115343360,0,2,-1,0,65536]],[[234538792,115343360,0,2,-1,0,65536]]]` vs `[[[234538640,115343360,0,2,-1,0,65536]],[[234538640,115343360,0,2,-1,0,65536]]]`.

### 2019-02-02 (2019/2/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-02-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[11,11]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-02-03 (2019/2/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-02-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[9,9]` vs `[14,14]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-02-04 (2019/2/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-02-04/attempt-2>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[4,4]` vs `[7,7]`.
- Repeatable difference in `eParamite_62` (`alive.62`) at offset 11, world frame 48. Controls and restores `[[[99942400,83886080,0,14,-1,0,65536]],[[99942400,83886080,0,14,-1,0,65536]]]` vs `[[[99942400,83886080,0,15,-1,0,65536]],[[99942400,83886080,0,15,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-02-05 (2019/2/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-02-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eAbe_43` (`alive.43`) at offset 0, world frame 37. Controls and restores `[[[167051264,83755008,83755008,140,0,0,55706]],[[167051264,83755008,83755008,140,0,0,55706]]]` vs `[[[167051264,83755008,83755008,0,0,0,55706]],[[167051264,83755008,83755008,0,0,0,55706]]]`.
- Repeatable difference in `eBeeSwarm_95` (`count.95`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[0,0]`.
- Repeatable difference in `abe.health_fp` (`abe.health_fp`) at offset 8, world frame 45. Controls and restores `[45876,45876]` vs `[55706,55706]`.
- Assertion failed at offset 0. Gameplay anchor has a living Abe on intended screen, `abe.health_fp`, expected `65536`, observed `[55706,55706,55706,55706]` in control/control/restore/restore order.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-02-06 (2019/2/6)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-02-06/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[7,7]` vs `[10,10]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-02-07 (2019/2/7)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-02-07/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMeat_54` (`alive.54`) at offset 0, world frame 37. Controls and restores `[[[234899200,47972352,0,0,0,0,65536]],[[234899200,47972352,0,0,0,0,65536]]]` vs `[null,null]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[10,10]`.
- Repeatable difference in `eMeat_54` (`count.54`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[0,0]`.
- Repeatable difference in `eParticle_93` (`count.93`) at offset 12, world frame 49. Controls and restores `[1,1]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-02-08 (2019/2/8)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-02-08/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eChimeLock_14` (`alive.14`) at offset 0, world frame 37. Controls and restores `[[[96006448,15180197,0,0,0,0,65536]],[[96006448,15180197,0,0,0,0,65536]]]` vs `[[[95751888,15211940,0,0,0,0,65536],[96006448,15180197,0,0,0,0,65536]],[[95751888,15211940,0,0,0,0,65536],[96006448,15180197,0,0,0,0,65536]]]`.
- Repeatable difference in `eBells_13` (`count.13`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[6,6]`.
- Repeatable difference in `eChimeLock_14` (`count.14`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[2,2]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-02-09 (2019/2/9)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-02-09/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eParamite_62` (`alive.62`) at offset 0, world frame 37. Controls and restores `[[[220726793,21090304,0,8,-1,3,65536]],[[220726793,21090304,0,8,-1,3,65536]]]` vs `[[[220726706,21100544,0,8,-1,3,65536]],[[220726706,21100544,0,8,-1,3,65536]]]`.

### 2019-02-10 (2019/2/10)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-02-10/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[9,9]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-02-12 (2019/2/12)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-02-12/attempt-2>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[5,5]` vs `[4,4]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-02-14 (2019/2/14)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-02-14/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[9,9]` vs `[8,8]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-03-03 (2019/3/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-03-03/resume-34548/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[7,7]` vs `[10,10]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-03-04 (2019/3/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-03-04/resume-34548/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlog_89` (`alive.89`) at offset 0, world frame 37. Controls and restores `[[[85393408,15921152,0,16,-1,0,65536]],[[85393408,15921152,0,16,-1,0,65536]]]` vs `[[[85393408,15921152,0,16,-1,16,65536]],[[85393408,15921152,0,16,-1,16,65536]]]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-03-05 (2019/3/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-03-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[4,4]` vs `[7,7]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-04-02 (2019/4/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-04-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[4,4]` vs `[3,3]`.

### 2019-04-04 (2019/4/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-04-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[3,3]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-04-05 (2019/4/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-04-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[9,9]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-04-06 (2019/4/6)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-04-06/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eChimeLock_14` (`alive.14`) at offset 0, world frame 37. Controls and restores `[[[97120560,110404005,0,0,0,0,65536]],[[97120560,110404005,0,0,0,0,65536]]]` vs `[[[96866000,110435748,0,0,0,0,65536],[97120560,110404005,0,0,0,0,65536]],[[96866000,110435748,0,0,0,0,65536],[97120560,110404005,0,0,0,0,65536]]]`.
- Repeatable difference in `eBells_13` (`count.13`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[6,6]`.
- Repeatable difference in `eChimeLock_14` (`count.14`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[2,2]`.
- Repeatable difference in `eParamite_62` (`alive.62`) at offset 11, world frame 48. Controls and restores `[[[91029504,115144704,0,14,-1,3,65536]],[[91029504,115144704,0,14,-1,3,65536]]]` vs `[[[91029504,115144704,0,15,-1,3,65536]],[[91029504,115144704,0,15,-1,3,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-04-07 (2019/4/7)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-04-07/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[9,9]` vs `[12,12]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-04-08 (2019/4/8)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-04-08/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[5,5]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-05-02 (2019/5/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-05-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eChimeLock_14` (`alive.14`) at offset 0, world frame 37. Controls and restores `[[[169931056,76390821,0,0,0,0,65536]],[[169931056,76390821,0,0,0,0,65536]]]` vs `[[[169676496,76422564,0,0,0,0,65536],[169931056,76390821,0,0,0,0,65536]],[[169676496,76422564,0,0,0,0,65536],[169931056,76390821,0,0,0,0,65536]]]`.
- Repeatable difference in `eBells_13` (`count.13`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[6,6]`.
- Repeatable difference in `eChimeLock_14` (`count.14`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[2,2]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-05-04 (2019/5/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-05-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eParamite_62` (`alive.62`) at offset 16, world frame 53. Controls and restores Full arrays in the case results and observations..
- Pixel digest differences begin at capture offset 21. Compare retained BMPs.

### 2019-05-07 (2019/5/7)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-05-07/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eParamite_62` (`alive.62`) at offset 29, world frame 66. Controls and restores `[[[20643840,85127168,0,14,-1,3,65536]],[[20643840,85127168,0,14,-1,3,65536]]]` vs `[[[20643840,85127168,0,15,-1,3,65536]],[[20643840,85127168,0,15,-1,3,65536]]]`.

### 2019-06-05 (2019/6/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-06-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[11,11]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-06-06 (2019/6/6)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-06-06/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[7,7]` vs `[10,10]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-07-04 (2019/7/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-07-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlog_89` (`alive.89`) at offset 0, world frame 37. Controls and restores `[[[18284544,19791872,0,16,-1,0,65536]],[[18284544,19791872,0,16,-1,0,65536]]]` vs `[[[18284544,19791872,0,16,-1,16,65536]],[[18284544,19791872,0,16,-1,16,65536]]]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2019-07-05 (2019/7/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2019-07-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eChimeLock_14` (`alive.14`) at offset 0, world frame 37. Controls and restores `[[[297070896,14262693,0,0,0,0,65536]],[[297070896,14262693,0,0,0,0,65536]]]` vs `[[[296816336,14294436,0,0,0,0,65536],[297070896,14262693,0,0,0,0,65536]],[[296816336,14294436,0,0,0,0,65536],[297070896,14262693,0,0,0,0,65536]]]`.
- Repeatable difference in `eBells_13` (`count.13`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[6,6]`.
- Repeatable difference in `eChimeLock_14` (`count.14`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[2,2]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-01-01 (2020/1/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-01-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[5,5]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-01-02 (2020/1/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-01-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-01-03 (2020/1/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-01-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[220514080,20709376,0,2,-1,0,65536],[292945920,14286848,0,33,0,0,65536]],[[220514080,20709376,0,2,-1,0,65536],[292945920,14286848,0,33,0,0,65536]]]` vs `[[[220513936,20709376,0,2,-1,0,65536],[292945920,14286848,0,33,0,0,65536]],[[220513936,20709376,0,2,-1,0,65536],[292945920,14286848,0,33,0,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-01-04 (2020/1/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-01-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[10,10]` vs `[6,6]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-01-05 (2020/1/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-01-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 7, world frame 44. Controls and restores `[14,14]` vs `[15,15]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-01-06 (2020/1/6)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-01-06/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[91575640,52166656,0,2,5,0,65536],[94306304,52166656,0,31,-1,0,65536]],[[91575640,52166656,0,2,5,0,65536],[94306304,52166656,0,31,-1,0,65536]]]` vs `[[[91575440,52166656,0,2,5,0,65536],[94306304,52166656,0,31,-1,0,65536]],[[91575440,52166656,0,2,5,0,65536],[94306304,52166656,0,31,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-01-08 (2020/1/8)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-01-08/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[5,5]` vs `[4,4]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Repeatable difference in `eDove_22` (`count.22`) at offset 30, world frame 67. Controls and restores `[5,5]` vs `[4,4]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-01-09 (2020/1/9)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-01-09/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[364380160,76937216,76937216,22,-1,0,65536],[367656960,76937216,76937216,23,-1,0,65536]],[[364380160,76937216,76937216,22,-1,0,65536],[367656960,76937216,76937216,23,-1,0,65536]]]` vs `[[[364380160,76937216,76873728,22,-1,0,65536],[367656960,76937216,76873728,23,-1,0,65536]],[[364380160,76937216,76873728,22,-1,0,65536],[367656960,76937216,76873728,23,-1,0,65536]]]`.

### 2020-02-01 (2020/2/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-02-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[13,13]` vs `[11,11]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-02-02 (2020/2/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-02-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[9,9]` vs `[12,12]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-02-03 (2020/2/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-02-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[40486688,20639744,0,2,-1,0,65536]],[[40486688,20639744,0,2,-1,0,65536]]]` vs `[[[40486544,20639744,0,2,-1,0,65536]],[[40486544,20639744,0,2,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[9,9]` vs `[8,8]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-02-04 (2020/2/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-02-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[42125088,20639744,0,2,-1,0,65536]],[[42125088,20639744,0,2,-1,0,65536]]]` vs `[[[42124944,20639744,0,2,-1,0,65536]],[[42124944,20639744,0,2,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-02-05 (2020/2/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-02-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[5,5]` vs `[2,2]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-02-06 (2020/2/6)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-02-06/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[4,4]` vs `[2,2]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-02-07 (2020/2/7)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-02-07/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[17,17]` vs `[21,21]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-02-08 (2020/2/8)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-02-08/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[361103360,52164608,52164608,23,-1,0,65536],[369295360,52162560,52162560,22,-1,0,65536]],[[361103360,52164608,52164608,23,-1,0,65536],[369295360,52162560,52162560,22,-1,0,65536]]]` vs `[[[361103360,52164608,52101120,23,-1,0,65536],[369295360,52162560,52101120,22,-1,0,65536]],[[361103360,52164608,52101120,23,-1,0,65536],[369295360,52162560,52101120,22,-1,0,65536]]]`.
- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[358008608,52166656,0,2,-1,0,65536],[367656960,52166656,0,0,0,0,65536]],[[358008608,52166656,0,2,-1,0,65536],[367656960,52166656,0,0,0,0,65536]]]` vs `[[[358008464,52166656,0,2,-1,0,65536],[367656960,52166656,0,0,0,0,65536]],[[358008464,52166656,0,2,-1,0,65536],[367656960,52166656,0,0,0,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[12,12]` vs `[17,17]`.
- Repeatable difference in `eDove_22` (`count.22`) at offset 13, world frame 50. Controls and restores `[6,6]` vs `[5,5]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-02-09 (2020/2/9)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-02-09/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[307101696,20705280,20705280,23,-1,0,65536]],[[307101696,20705280,20705280,23,-1,0,65536]]]` vs `[[[307101696,20705280,20643840,23,-1,0,65536]],[[307101696,20705280,20643840,23,-1,0,65536]]]`.
- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[302732632,14219264,0,2,-1,0,65536]],[[302732632,14219264,0,2,-1,0,65536]]]` vs `[[[302732432,14219264,0,2,-1,0,65536]],[[302732432,14219264,0,2,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[11,11]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-02-10 (2020/2/10)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-02-10/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[302011736,14219264,0,2,-1,0,65536]],[[302011736,14219264,0,2,-1,0,65536]]]` vs `[[[302011536,14219264,0,2,-1,0,65536]],[[302011536,14219264,0,2,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[9,9]` vs `[13,13]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-03-01 (2020/3/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-03-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[8,8]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-03-03 (2020/3/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-03-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[11,11]` vs `[14,14]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-03-04 (2020/3/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-03-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-03-07 (2020/3/7)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-03-07/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[28835840,20574208,20574208,23,-1,0,65536]],[[28835840,20574208,20574208,23,-1,0,65536]]]` vs `[[[28835840,20574208,20512768,23,-1,0,65536]],[[28835840,20574208,20512768,23,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[5,5]` vs `[4,4]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-04-01 (2020/4/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[11,11]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-04-02 (2020/4/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[10,10]` vs `[13,13]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-04-03 (2020/4/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[10,10]`.
- Repeatable difference in `eSlog_89` (`alive.89`) at offset 8, world frame 45. Controls and restores `[[[287637504,14217216,0,6,-1,0,65536]],[[287637504,14217216,0,6,-1,0,65536]]]` vs `[[[287637504,14217216,0,0,-1,0,65536]],[[287637504,14217216,0,0,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-04-04 (2020/4/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[5,5]`.

### 2020-04-05 (2020/4/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[5,5]`.
- Repeatable difference in `eSlog_89` (`alive.89`) at offset 8, world frame 45. Controls and restores `[[[159121408,20512768,0,6,-1,0,65536]],[[159121408,20512768,0,6,-1,0,65536]]]` vs `[[[159121408,20512768,0,0,-1,0,65536]],[[159121408,20512768,0,0,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-04-06 (2020/4/6)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-06/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlog_89` (`alive.89`) at offset 0, world frame 37. Controls and restores `[[[93454336,14090240,0,16,-1,0,65536]],[[93454336,14090240,0,16,-1,0,65536]]]` vs `[[[93454336,14090240,0,16,-1,16,65536]],[[93454336,14090240,0,16,-1,16,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[9,9]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-04-07 (2020/4/7)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-07/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[9,9]` vs `[11,11]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-04-08 (2020/4/8)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-08/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[9,9]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-04-09 (2020/4/9)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-09/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlog_89` (`alive.89`) at offset 0, world frame 37. Controls and restores `[[[18284544,83621888,0,16,-1,0,65536]],[[18284544,83621888,0,16,-1,0,65536]]]` vs `[[[18284544,83621888,0,16,-1,16,65536]],[[18284544,83621888,0,16,-1,16,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[4,4]` vs `[3,3]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-04-10 (2020/4/10)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-10/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[104136704,83488768,83488768,23,-1,0,65536]],[[104136704,83488768,83488768,23,-1,0,65536]]]` vs `[[[104136704,83488768,83427328,23,-1,0,65536]],[[104136704,83488768,83427328,23,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-04-11 (2020/4/11)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-11/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[5,5]` vs `[4,4]`.

### 2020-04-12 (2020/4/12)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-12/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlog_89` (`alive.89`) at offset 0, world frame 37. Controls and restores `[[[239271936,76937216,0,16,-1,0,65536]],[[239271936,76937216,0,16,-1,0,65536]]]` vs `[[[239271936,76937216,0,16,-1,16,65536]],[[239271936,76937216,0,16,-1,16,65536]]]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-04-13 (2020/4/13)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-13/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[9,9]`.
- Repeatable difference in `eSlog_89` (`alive.89`) at offset 8, world frame 45. Controls and restores `[[[357105664,52035584,0,6,-1,0,65536]],[[357105664,52035584,0,6,-1,0,65536]]]` vs `[[[357105664,52035584,0,0,-1,0,65536]],[[357105664,52035584,0,0,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-06-01 (2020/6/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-06-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[290717696,22214656,22214656,23,-1,0,65536]],[[290717696,22214656,22214656,23,-1,0,65536]]]` vs `[[[290717696,22214656,22151168,23,-1,0,65536]],[[290717696,22214656,22151168,23,-1,0,65536]]]`.
- Repeatable difference in `eTimedMine_8` (`alive.8`) at offset 0, world frame 37. Controls and restores `[[[286060544,5959680,0,0,0,0,65536]],[[286060544,5959680,0,0,0,0,65536]]]` vs `[[[286064640,5959680,0,0,0,0,65536]],[[286064640,5959680,0,0,0,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-06-02 (2020/6/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-06-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eScrab_77` (`alive.77`) at offset 28, world frame 65. Controls and restores `[[[223608832,22214656,0,22,-1,0,65536]],[[223608832,22214656,0,22,-1,0,65536]]]` vs `[[[223608832,22214656,0,1,1,0,65536]],[[223608832,22214656,0,1,1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-06-04 (2020/6/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-06-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eTimedMine_8` (`alive.8`) at offset 0, world frame 37. Controls and restores `[[[85391360,3143680,0,0,0,0,65536]],[[85391360,3143680,0,0,0,0,65536]]]` vs `[[[85393408,3143680,0,0,0,0,65536]],[[85393408,3143680,0,0,0,0,65536]]]`.
- Repeatable difference in `eScrab_77` (`alive.77`) at offset 25, world frame 62. Controls and restores `[[[91029504,22277120,0,1,1,0,65536]],[[91029504,22277120,0,1,1,0,65536]]]` vs `[[[91029504,22277120,0,22,-1,0,65536]],[[91029504,22277120,0,22,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-06-05 (2020/6/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-06-05/attempt-2>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eScrab_77` (`alive.77`) at offset 17, world frame 54. Controls and restores `[[[38666240,22211072,0,20,-1,0,65536]],[[38666240,22211072,0,20,-1,0,65536]]]` vs `[[[38666240,22211072,0,10,-1,0,65536]],[[38666240,22211072,0,10,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-06-07 (2020/6/7)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-06-07/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[104136704,77068288,77068288,22,-1,0,65536],[105775104,77066240,77066240,23,-1,0,65536]],[[104136704,77068288,77068288,22,-1,0,65536],[105775104,77066240,77066240,23,-1,0,65536]]]` vs `[[[104136704,77068288,77004800,22,-1,0,65536],[105775104,77066240,77004800,23,-1,0,65536]],[[104136704,77068288,77004800,22,-1,0,65536],[105775104,77066240,77004800,23,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[7,7]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2020-06-08 (2020/6/8)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2020-06-08/attempt-2>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eScrab_77` (`alive.77`) at offset 0, world frame 37. Controls and restores `[[[223608867,83619840,0,3,-1,0,65536]],[[223608867,83619840,0,3,-1,0,65536]]]` vs `[[[223608617,83619840,0,3,-1,0,65536]],[[223608617,83619840,0,3,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2021-02-02 (2021/2/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2021-02-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[11,11]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2021-02-03 (2021/2/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2021-02-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlog_89` (`alive.89`) at offset 0, world frame 37. Controls and restores `[[[92209152,20639744,0,16,-1,0,65536]],[[92209152,20639744,0,16,-1,0,65536]]]` vs `[[[92209152,20639744,0,16,-1,16,65536]],[[92209152,20639744,0,16,-1,16,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[10,10]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2021-03-01 (2021/3/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2021-03-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[5,5]` vs `[8,8]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2021-03-03 (2021/3/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2021-03-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[7,7]` vs `[10,10]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2021-03-06 (2021/3/6)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2021-03-06/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlog_89` (`alive.89`) at offset 8, world frame 45. Controls and restores `[[[33030144,52164608,0,6,-1,0,65536]],[[33030144,52164608,0,6,-1,0,65536]]]` vs `[[[33030144,52164608,0,0,-1,0,65536]],[[33030144,52164608,0,0,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2021-04-01 (2021/4/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2021-04-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eTimedMine_8` (`alive.8`) at offset 0, world frame 37. Controls and restores Full arrays in the case results and observations..
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2021-04-02 (2021/4/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2021-04-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[11,11]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2021-04-03 (2021/4/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2021-04-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eTimedMine_8` (`alive.8`) at offset 0, world frame 37. Controls and restores `[[[236376064,17027072,0,0,0,0,65536]],[[236376064,17027072,0,0,0,0,65536]]]` vs `[[[236376064,17031168,0,0,0,0,65536]],[[236376064,17031168,0,0,0,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[4,4]` vs `[7,7]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2021-04-06 (2021/4/6)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2021-04-06/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eTimedMine_8` (`alive.8`) at offset 0, world frame 37. Controls and restores `[[[39233536,12691456,0,0,0,0,65536]],[[39233536,12691456,0,0,0,0,65536]]]` vs `[[[39233536,12690944,0,0,0,0,65536]],[[39233536,12690944,0,0,0,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[4,4]` vs `[7,7]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 21, world frame 58. Controls and restores `[0,0]` vs `[1,1]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2021-04-07 (2021/4/7)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-yards/desktop/evidence/2021-04-07/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[10,10]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-01-01 (2022/1/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-01-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[9,9]` vs `[5,5]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-01-02 (2022/1/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-01-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[224154968,45676544,0,2,0,0,65536]],[[224154968,45676544,0,2,0,0,65536]]]` vs `[[[224154768,45676544,0,2,0,0,65536]],[[224154768,45676544,0,2,0,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-01-03 (2022/1/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-01-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[4,4]` vs `[3,3]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-01-04 (2022/1/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-01-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[107595552,52475904,0,2,-1,0,65536]],[[107595552,52475904,0,2,-1,0,65536]]]` vs `[[[107595408,52486144,0,2,-1,0,65536]],[[107595408,52486144,0,2,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-01-05 (2022/1/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-01-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[109233952,52475904,0,2,-1,0,65536]],[[109233952,52475904,0,2,-1,0,65536]]]` vs `[[[109233808,52486144,0,2,-1,0,65536]],[[109233808,52486144,0,2,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-02-04 (2022/2/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-02-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eTimedMine_8` (`alive.8`) at offset 0, world frame 37. Controls and restores `[[[168181760,44646400,0,0,0,0,65536]],[[168181760,44646400,0,0,0,0,65536]]]` vs `[[[168181760,44648448,0,0,0,0,65536]],[[168181760,44648448,0,0,0,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-02-06 (2022/2/6)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-02-06/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eTimedMine_8` (`alive.8`) at offset 0, world frame 37. Controls and restores `[[[152956928,105443328,0,0,0,0,65536],[165484544,104470528,0,0,0,0,65536]],[[152956928,105443328,0,0,0,0,65536],[165484544,104470528,0,0,0,0,65536]]]` vs `[[[152961024,105443328,0,0,0,0,65536],[165484544,104474624,0,0,0,0,65536]],[[152961024,105443328,0,0,0,0,65536],[165484544,104474624,0,0,0,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-03-01 (2022/3/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-03-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eTimedMine_8` (`alive.8`) at offset 0, world frame 37. Controls and restores Full arrays in the case results and observations..
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[5,5]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-03-02 (2022/3/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-03-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eTimedMine_8` (`alive.8`) at offset 0, world frame 37. Controls and restores Full arrays in the case results and observations..
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-03-03 (2022/3/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-03-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eTimedMine_8` (`alive.8`) at offset 0, world frame 37. Controls and restores Full arrays in the case results and observations..
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-04-03 (2022/4/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-04-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eHoney_47` (`count.47`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-04-11 (2022/4/11)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-04-11/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[7,7]` vs `[9,9]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-04-12 (2022/4/12)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-04-12/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[6,6]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-06-01 (2022/6/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-06-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eTimedMine_8` (`alive.8`) at offset 0, world frame 37. Controls and restores `[[[235567104,112392192,0,0,0,0,65536]],[[235567104,112392192,0,0,0,0,65536]]]` vs `[[[235567104,112394240,0,0,0,0,65536]],[[235567104,112394240,0,0,0,0,65536]]]`.
- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[227701192,110755840,0,2,0,0,65536],[236126208,110755840,0,0,0,0,65536]],[[227701192,110755840,0,2,0,0,65536],[236126208,110755840,0,0,0,0,65536]]]` vs `[[[227700964,110755840,0,2,0,0,65536],[236126208,110755840,0,0,0,0,65536]],[[227700964,110755840,0,2,0,0,65536],[236126208,110755840,0,0,0,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[2,2]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-06-02 (2022/6/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-06-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[4,4]` vs `[3,3]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-06-08 (2022/6/8)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-06-08/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[5,5]` vs `[4,4]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-06-09 (2022/6/9)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-06-09/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[40668728,110428160,0,2,-1,0,65536]],[[40668728,110428160,0,2,-1,0,65536]]]` vs `[[[40668700,110428160,0,2,-1,0,65536]],[[40668700,110428160,0,2,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-06-10 (2022/6/10)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-06-10/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[40275510,110428160,0,2,-1,0,65536]],[[40275510,110428160,0,2,-1,0,65536]]]` vs `[[[40275484,110428160,0,2,-1,0,65536]],[[40275484,110428160,0,2,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-07-09 (2022/7/9)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-07-09/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eTimedMine_8` (`alive.8`) at offset 0, world frame 37. Controls and restores `[[[101124096,113248256,0,0,0,0,65536]],[[101124096,113248256,0,0,0,0,65536]]]` vs `[[[101124096,113250304,0,0,0,0,65536]],[[101124096,113250304,0,0,0,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[5,5]` vs `[8,8]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-07-10 (2022/7/10)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-07-10/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[7,7]` vs `[9,9]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-07-12 (2022/7/12)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-07-12/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eTimedMine_8` (`alive.8`) at offset 0, world frame 37. Controls and restores `[[[235599872,117569536,0,0,0,0,65536]],[[235599872,117569536,0,0,0,0,65536]]]` vs `[[[235601920,117569536,0,0,0,0,65536]],[[235601920,117569536,0,0,0,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-07-14 (2022/7/14)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-07-14/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[9,9]` vs `[11,11]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-07-15 (2022/7/15)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-07-15/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[372390112,77266944,0,2,0,0,65536],[437321728,82509824,0,33,0,0,65536]],[[372390112,77266944,0,2,0,0,65536],[437321728,82509824,0,33,0,0,65536]]]` vs `[[[372390000,77266944,0,2,0,0,65536],[437321728,82509824,0,33,0,0,65536]],[[372390000,77266944,0,2,0,0,65536],[437321728,82509824,0,33,0,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[4,4]` vs `[6,6]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-07-16 (2022/7/16)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-07-16/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[371734744,77266944,0,2,0,0,65536],[438042624,82509824,0,33,0,0,65536]],[[371734744,77266944,0,2,0,0,65536],[438042624,82509824,0,33,0,0,65536]]]` vs `[[[371734640,77266944,0,2,0,0,65536],[438042624,82509824,0,33,0,0,65536]],[[371734640,77266944,0,2,0,0,65536],[438042624,82509824,0,33,0,0,65536]]]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-07-17 (2022/7/17)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-07-17/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-08-01 (2022/8/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-08-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[2,2]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-08-02 (2022/8/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-08-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eTimedMine_8` (`alive.8`) at offset 0, world frame 37. Controls and restores `[[[169441643,17825792,0,0,0,0,65536]],[[169441643,17825792,0,0,0,0,65536]]]` vs `[[[169441597,17825792,0,0,0,0,65536]],[[169441597,17825792,0,0,0,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-09-02 (2022/9/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-09-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[7,7]` vs `[4,4]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-09-03 (2022/9/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-09-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[2,2]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-09-04 (2022/9/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-09-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eTimedMine_8` (`alive.8`) at offset 0, world frame 37. Controls and restores `[[[103324961,81549232,0,0,0,0,65536]],[[103324961,81549232,0,0,0,0,65536]]]` vs `[[[103324791,81549301,0,0,0,0,65536]],[[103324791,81549301,0,0,0,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[2,2]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-09-05 (2022/9/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-09-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlog_89` (`alive.89`) at offset 8, world frame 45. Controls and restores `[[[159776768,20705280,0,0,-1,0,65536],[166723584,20707328,0,0,-1,0,65536]],[[159776768,20705280,0,0,-1,0,65536],[166723584,20707328,0,0,-1,0,65536]]]` vs `[[[159776768,20705280,0,6,-1,0,65536],[166723584,20707328,0,0,-1,0,65536]],[[159776768,20705280,0,6,-1,0,65536],[166723584,20707328,0,0,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 21. Compare retained BMPs.

### 2022-09-06 (2022/9/6)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-09-06/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[7,7]` vs `[4,4]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2022-09-07 (2022/9/7)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2022-09-07/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlog_89` (`alive.89`) at offset 8, world frame 45. Controls and restores `[[[304742400,21364736,0,6,-1,0,65536]],[[304742400,21364736,0,6,-1,0,65536]]]` vs `[[[304742400,21364736,0,0,-1,0,65536]],[[304742400,21364736,0,0,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-01-01 (2023/1/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-01-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[305696312,16248832,0,2,-1,0,65536],[309956152,16248832,0,2,-1,0,65536]],[[305696312,16248832,0,2,-1,0,65536],[309956152,16248832,0,2,-1,0,65536]]]` vs `[[[305696284,16248832,0,2,-1,0,65536],[309956124,16248832,0,2,-1,0,65536]],[[305696284,16248832,0,2,-1,0,65536],[309956124,16248832,0,2,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-01-02 (2023/1/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-01-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores Full arrays in the case results and observations..
- Repeatable difference in `eNone_0` (`count.0`) at offset 35, world frame 72. Controls and restores `[6,6]` vs `[7,7]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-01-03 (2023/1/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-01-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores Full arrays in the case results and observations..
- Repeatable difference in `eParticle_93` (`count.93`) at offset 0, world frame 37. Controls and restores `[26,26]` vs `[18,18]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-01-04 (2023/1/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-01-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[501153792,16384000,0,6,6,0,65536],[557616694,16314368,0,2,-1,0,65536]],[[501153792,16384000,0,6,6,0,65536],[557616694,16314368,0,2,-1,0,65536]]]` vs `[[[501153792,16384000,0,6,6,0,65536],[557616668,16314368,0,2,-1,0,65536]],[[501153792,16384000,0,6,6,0,65536],[557616668,16314368,0,2,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[5,5]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-01-05 (2023/1/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-01-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[503680566,16384000,0,2,-1,0,65536],[555483136,16314368,0,43,-1,0,65536]],[[503680566,16384000,0,2,-1,0,65536],[555483136,16314368,0,43,-1,0,65536]]]` vs `[[[503680540,16384000,0,2,-1,0,65536],[555483136,16314368,0,43,-1,0,65536]],[[503680540,16384000,0,2,-1,0,65536],[555483136,16314368,0,43,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-01-07 (2023/1/7)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-01-07/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[7,7]` vs `[6,6]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-01-08 (2023/1/8)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-01-08/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[22282240,14090240,14090240,23,-1,0,65536],[25559040,14088192,14088192,22,-1,0,65536]],[[22282240,14090240,14090240,23,-1,0,65536],[25559040,14088192,14088192,22,-1,0,65536]]]` vs `[[[22282240,14090240,14090240,23,-1,0,65536],[25559040,14088192,14024704,22,-1,0,65536]],[[22282240,14090240,14090240,23,-1,0,65536],[25559040,14088192,14024704,22,-1,0,65536]]]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 9, world frame 46. Controls and restores `[1,1]` vs `[2,2]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-02-01 (2023/2/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-02-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[10,10]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-02-02 (2023/2/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-02-02/attempt-2>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[14,14]` vs `[18,18]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-02-04 (2023/2/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-02-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eChimeLock_14` (`alive.14`) at offset 0, world frame 37. Controls and restores `[[[167637296,51224997,0,0,0,0,65536]],[[167637296,51224997,0,0,0,0,65536]]]` vs `[[[167382736,51256740,0,0,0,0,65536],[167637296,51224997,0,0,0,0,65536]],[[167382736,51256740,0,0,0,0,65536],[167637296,51224997,0,0,0,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[7,7]` vs `[9,9]`.
- Repeatable difference in `eBells_13` (`count.13`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[6,6]`.
- Repeatable difference in `eChimeLock_14` (`count.14`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[2,2]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-02-05 (2023/2/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-02-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[7,7]` vs `[9,9]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-02-06 (2023/2/6)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-02-06/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[10,10]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-03-01 (2023/3/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-03-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eTimedMine_8` (`alive.8`) at offset 0, world frame 37. Controls and restores `[[[95873119,19696966,0,0,0,0,65536]],[[95873119,19696966,0,0,0,0,65536]]]` vs `[[[95873050,19696890,0,0,0,0,65536]],[[95873050,19696890,0,0,0,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[9,9]` vs `[14,14]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-03-02 (2023/3/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-03-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[8,8]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-03-03 (2023/3/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-03-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[90075592,82376704,0,2,-1,0,65536],[92849952,84934656,0,2,-1,0,65536]],[[90075592,82376704,0,2,-1,0,65536],[92849952,84934656,0,2,-1,0,65536]]]` vs `[[[90075364,82376704,0,2,-1,0,65536],[92849808,84934656,0,2,-1,0,65536]],[[90075364,82376704,0,2,-1,0,65536],[92849808,84934656,0,2,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[5,5]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-03-04 (2023/3/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-03-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[11,11]` vs `[9,9]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 11, world frame 48. Controls and restores `[2,2]` vs `[1,1]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-03-05 (2023/3/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-03-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eChimeLock_14` (`alive.14`) at offset 0, world frame 37. Controls and restores `[[[232124720,77439397,0,0,0,0,65536]],[[232124720,77439397,0,0,0,0,65536]]]` vs `[[[231870160,77471140,0,0,0,0,65536],[232124720,77439397,0,0,0,0,65536]],[[231870160,77471140,0,0,0,0,65536],[232124720,77439397,0,0,0,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[2,2]`.
- Repeatable difference in `eBells_13` (`count.13`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[6,6]`.
- Repeatable difference in `eChimeLock_14` (`count.14`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[2,2]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-04-01 (2023/4/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-04-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[5,5]` vs `[4,4]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-04-03 (2023/4/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-04-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[4,4]` vs `[3,3]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-04-05 (2023/4/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-04-05/attempt-2>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eChimeLock_14` (`alive.14`) at offset 0, world frame 37. Controls and restores `[[[297398576,77046181,0,0,0,0,65536]],[[297398576,77046181,0,0,0,0,65536]]]` vs `[[[297144016,77077924,0,0,0,0,65536],[297398576,77046181,0,0,0,0,65536]],[[297144016,77077924,0,0,0,0,65536],[297398576,77046181,0,0,0,0,65536]]]`.
- Repeatable difference in `eBells_13` (`count.13`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[6,6]`.
- Repeatable difference in `eChimeLock_14` (`count.14`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[2,2]`.
- Repeatable difference in `eScrab_77` (`alive.77`) at offset 31, world frame 68. Controls and restores `[[[297271296,82309632,0,22,-1,0,65536]],[[297271296,82309632,0,22,-1,0,65536]]]` vs `[[[297271296,82309632,0,1,1,0,65536]],[[297271296,82309632,0,1,1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-04-07 (2023/4/7)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-04-07/attempt-2>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[2,2]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-05-02 (2023/5/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-05-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eBat_6` (`count.6`) at offset 14, world frame 51. Controls and restores `[5,5]` vs `[4,4]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-05-07 (2023/5/7)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-05-07/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eScrab_77` (`alive.77`) at offset 31, world frame 68. Controls and restores `[[[428212224,52096512,0,22,-1,0,65536]],[[428212224,52096512,0,22,-1,0,65536]]]` vs `[[[428212224,52096512,0,1,1,0,65536]],[[428212224,52096512,0,1,1,0,65536]]]`.

### 2023-05-08 (2023/5/8)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-05-08/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eChimeLock_14` (`alive.14`) at offset 0, world frame 37. Controls and restores `[[[288289072,13738405,0,0,0,0,65536]],[[288289072,13738405,0,0,0,0,65536]]]` vs `[[[288034512,13770148,0,0,0,0,65536],[288289072,13738405,0,0,0,0,65536]],[[288034512,13770148,0,0,0,0,65536],[288289072,13738405,0,0,0,0,65536]]]`.
- Repeatable difference in `eBells_13` (`count.13`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[6,6]`.
- Repeatable difference in `eChimeLock_14` (`count.14`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[2,2]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-06-01 (2023/6/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-06-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[7,7]` vs `[9,9]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-06-02 (2023/6/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-06-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[7,7]` vs `[9,9]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-06-03 (2023/6/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-06-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[10,10]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-06-04 (2023/6/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-06-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eChimeLock_14` (`alive.14`) at offset 0, world frame 37. Controls and restores `[[[303886640,44081573,0,0,0,0,65536]],[[303886640,44081573,0,0,0,0,65536]]]` vs `[[[303632080,44113316,0,0,0,0,65536],[303886640,44081573,0,0,0,0,65536]],[[303632080,44113316,0,0,0,0,65536],[303886640,44081573,0,0,0,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[10,10]`.
- Repeatable difference in `eBells_13` (`count.13`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[6,6]`.
- Repeatable difference in `eChimeLock_14` (`count.14`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[2,2]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-06-05 (2023/6/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-06-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[10,10]` vs `[12,12]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-06-06 (2023/6/6)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-06-06/attempt-2>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[11,11]` vs `[13,13]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-06-10 (2023/6/10)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-06-10/attempt-2>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[94306304,13957120,13957120,23,-1,0,65536]],[[94306304,13957120,13957120,23,-1,0,65536]]]` vs `[[[94306304,13957120,13893632,23,-1,0,65536]],[[94306304,13957120,13893632,23,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[4,4]` vs `[3,3]`.
- Repeatable difference in `eScrab_77` (`alive.77`) at offset 24, world frame 61. Controls and restores `[[[97583104,20773888,0,22,-1,0,65536]],[[97583104,20773888,0,22,-1,0,65536]]]` vs `[[[97583104,20773888,0,1,1,0,65536]],[[97583104,20773888,0,1,1,0,65536]]]`.

### 2023-06-11 (2023/6/11)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-06-11/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eTimedMine_8` (`alive.8`) at offset 0, world frame 37. Controls and restores `[[[19775778,17135117,0,0,0,0,65536]],[[19775778,17135117,0,0,0,0,65536]]]` vs `[[[19775537,17135289,0,0,0,0,65536]],[[19775537,17135289,0,0,0,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[12,12]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-06-12 (2023/6/12)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-06-12/attempt-2>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[7,7]` vs `[9,9]`.
- Repeatable difference in `eScrab_77` (`alive.77`) at offset 28, world frame 65. Controls and restores `[[[35389440,52231168,0,1,1,0,65536]],[[35389440,52231168,0,1,1,0,65536]]]` vs `[[[35389440,52231168,0,22,-1,0,65536]],[[35389440,52231168,0,22,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-07-01 (2023/7/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-07-01/attempt-2>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eChimeLock_14` (`alive.14`) at offset 0, world frame 37. Controls and restores `[[[34337072,45130149,0,0,0,0,65536]],[[34337072,45130149,0,0,0,0,65536]]]` vs `[[[34082512,45161892,0,0,0,0,65536],[34337072,45130149,0,0,0,0,65536]],[[34082512,45161892,0,0,0,0,65536],[34337072,45130149,0,0,0,0,65536]]]`.
- Repeatable difference in `eBells_13` (`count.13`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[6,6]`.
- Repeatable difference in `eChimeLock_14` (`count.14`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[2,2]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-07-05 (2023/7/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-07-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[10,10]` vs `[12,12]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-07-06 (2023/7/6)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-07-06/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[7,7]` vs `[9,9]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-08-04 (2023/8/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-08-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eChimeLock_14` (`alive.14`) at offset 0, world frame 37. Controls and restores `[[[491974960,47292837,0,0,0,0,65536]],[[491974960,47292837,0,0,0,0,65536]]]` vs `[[[491720400,47324580,0,0,0,0,65536],[491974960,47292837,0,0,0,0,65536]],[[491720400,47324580,0,0,0,0,65536],[491974960,47292837,0,0,0,0,65536]]]`.
- Repeatable difference in `eBells_13` (`count.13`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[6,6]`.
- Repeatable difference in `eChimeLock_14` (`count.14`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[2,2]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-08-08 (2023/8/8)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-08-08/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores Full arrays in the case results and observations..
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[4,4]` vs `[3,3]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-09-01 (2023/9/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-09-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[10,10]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-09-02 (2023/9/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-09-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[7,7]` vs `[4,4]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-09-03 (2023/9/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-09-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[10,10]` vs `[12,12]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-09-04 (2023/9/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-09-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[10,10]` vs `[15,15]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-09-05 (2023/9/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-09-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eChimeLock_14` (`alive.14`) at offset 0, world frame 37. Controls and restores `[[[31387952,15311269,0,0,0,0,65536]],[[31387952,15311269,0,0,0,0,65536]]]` vs `[[[31133392,15343012,0,0,0,0,65536],[31387952,15311269,0,0,0,0,65536]],[[31133392,15343012,0,0,0,0,65536],[31387952,15311269,0,0,0,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[5,5]` vs `[7,7]`.
- Repeatable difference in `eBells_13` (`count.13`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[6,6]`.
- Repeatable difference in `eChimeLock_14` (`count.14`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[2,2]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2023-10-01 (2023/10/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2023-10-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[37,37]` vs `[34,34]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-01-01 (2025/1/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-01-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-02-01 (2025/2/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-02-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[25559040,45346816,45346816,16,-1,0,65536]],[[25559040,45346816,45346816,16,-1,0,65536]]]` vs `[[[25559040,45346816,45285376,16,-1,0,65536]],[[25559040,45346816,45285376,16,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-02-02 (2025/2/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-02-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[92667904,45348864,45348864,23,-1,0,65536]],[[92667904,45348864,45348864,23,-1,0,65536]]]` vs `[[[92667904,45348864,45285376,23,-1,0,65536]],[[92667904,45348864,45285376,23,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-02-03 (2025/2/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-02-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[154861568,52033536,52033536,23,-1,0,65536]],[[154861568,52033536,52033536,23,-1,0,65536]]]` vs `[[[154861568,52033536,51970048,23,-1,0,65536]],[[154861568,52033536,51970048,23,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-02-05 (2025/2/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-02-05/attempt-2>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eTimedMine_8` (`alive.8`) at offset 0, world frame 37. Controls and restores `[[[239976448,17874944,0,0,0,0,65536]],[[239976448,17874944,0,0,0,0,65536]]]` vs `[[[239976448,17879040,0,0,0,0,65536]],[[239976448,17879040,0,0,0,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[14,14]` vs `[11,11]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-03-03 (2025/3/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-03-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[171245568,52099072,52099072,23,-1,0,65536]],[[171245568,52099072,52099072,23,-1,0,65536]]]` vs `[[[171245568,52099072,52035584,23,-1,0,65536]],[[171245568,52099072,52035584,23,-1,0,65536]]]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-03-05 (2025/3/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-03-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-10-01 (2025/10/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-10-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlog_89` (`alive.89`) at offset 8, world frame 45. Controls and restores `[[[19922944,13762560,0,6,-1,0,65536]],[[19922944,13762560,0,6,-1,0,65536]]]` vs `[[[19922944,13762560,0,0,-1,0,65536]],[[19922944,13762560,0,0,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-10-05 (2025/10/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-10-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[297271296,14020608,14020608,23,-1,0,65536],[300548096,14020608,14020608,23,-1,0,65536]],[[297271296,14020608,14020608,23,-1,0,65536],[300548096,14020608,14020608,23,-1,0,65536]]]` vs `[[[297271296,14020608,13959168,23,-1,0,65536],[300548096,14020608,13959168,23,-1,0,65536]],[[297271296,14020608,13959168,23,-1,0,65536],[300548096,14020608,13959168,23,-1,0,65536]]]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Variable in `eMudokon_75` (`alive.75`) at offset 21, world frame 58. Controls and restores `[[[297271296,14020608,14020608,22,-1,0,65536],[300548096,14020608,14020608,23,-1,0,65536]],[[297271296,14020608,14020608,22,-1,0,65536],[300548096,14020608,14020608,23,-1,0,65536]]]` vs `[[[297271296,14020608,13959168,23,-1,0,65536],[300548096,14020608,13959168,22,-1,0,65536]],[[297271296,14020608,13959168,22,-1,0,65536],[300548096,14020608,13959168,23,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-15-01 (2025/15/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores Full arrays in the case results and observations..
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[7,7]` vs `[10,10]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-15-03 (2025/15/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[11,11]` vs `[13,13]`.

### 2025-15-04 (2025/15/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[366018560,20774912,20774912,22,-1,0,65536],[372572160,20770816,20770816,16,-1,0,65536]],[[366018560,20774912,20774912,22,-1,0,65536],[372572160,20770816,20770816,16,-1,0,65536]]]` vs `[[[366018560,20774912,20774912,22,-1,0,65536],[372572160,20770816,20709376,16,-1,0,65536]],[[366018560,20774912,20774912,22,-1,0,65536],[372572160,20770816,20709376,16,-1,0,65536]]]`.
- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores Full arrays in the case results and observations..
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[8,8]`.

### 2025-15-07 (2025/15/7)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-07/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlog_89` (`alive.89`) at offset 0, world frame 37. Controls and restores `[[[565406358,32226456,20508672,4,-1,0,65536]],[[565406358,32226456,20508672,4,-1,0,65536]]]` vs `[[[565406358,32226456,20447232,4,-1,4,65536]],[[565406358,32226456,20447232,4,-1,4,65536]]]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-15-11 (2025/15/11)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-11/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[10,10]` vs `[19,19]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-15-12 (2025/15/12)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-12/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[302186496,83554304,83554304,16,-1,0,65536],[305463296,83558400,83558400,23,-1,0,65536]],[[302186496,83554304,83554304,16,-1,0,65536],[305463296,83558400,83558400,23,-1,0,65536]]]` vs `[[[302186496,83554304,83492864,16,-1,0,65536],[305463296,83558400,83558400,23,-1,0,65536]],[[302186496,83554304,83492864,16,-1,0,65536],[305463296,83558400,83558400,23,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[10,10]` vs `[16,16]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-15-13 (2025/15/13)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-13/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[501874688,51968000,51968000,16,-1,0,65536]],[[501874688,51968000,51968000,16,-1,0,65536]]]` vs `[[[501874688,51968000,51904512,16,-1,0,65536]],[[501874688,51968000,51904512,16,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[14,14]`.
- Repeatable difference in `eSlig_88` (`alive.88`) at offset 16, world frame 53. Controls and restores `[[[495321088,51965952,0,5,-1,0,65536],[504787400,51965952,0,1,-1,0,65536]],[[495321088,51965952,0,5,-1,0,65536],[504787400,51965952,0,1,-1,0,65536]]]` vs `[[[495321088,51965952,0,5,-1,0,65536],[504787400,51965952,0,1,0,0,65536]],[[495321088,51965952,0,5,-1,0,65536],[504787400,51965952,0,1,0,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-15-14 (2025/15/14)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-14/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[500236288,83423232,83423232,23,-1,0,65536]],[[500236288,83423232,83423232,23,-1,0,65536]]]` vs `[[[500236288,83423232,83361792,23,-1,0,65536]],[[500236288,83423232,83361792,23,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[14,14]` vs `[19,19]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-15-15 (2025/15/15)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-15/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[20643840,52162560,52162560,23,-1,0,65536],[37027840,52166656,52166656,16,-1,0,65536]],[[20643840,52162560,52162560,23,-1,0,65536],[37027840,52166656,52166656,16,-1,0,65536]]]` vs `[[[20643840,52162560,52101120,23,-1,0,65536],[37027840,52166656,52166656,16,-1,0,65536]],[[20643840,52162560,52101120,23,-1,0,65536],[37027840,52166656,52166656,16,-1,0,65536]]]`.
- Repeatable difference in `eSlog_89` (`alive.89`) at offset 0, world frame 37. Controls and restores `[[[31391744,52164608,0,16,-1,0,65536]],[[31391744,52164608,0,16,-1,0,65536]]]` vs `[[[31391744,52164608,0,16,-1,16,65536]],[[31391744,52164608,0,16,-1,16,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[9,9]` vs `[17,17]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-15-16 (2025/15/16)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-16/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[10,10]` vs `[16,16]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-15-17 (2025/15/17)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-17/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[10,10]` vs `[16,16]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-15-18 (2025/15/18)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-18/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[357826560,83488768,83488768,22,-1,0,65536],[361103360,83492864,83492864,16,-1,0,65536]],[[357826560,83488768,83488768,22,-1,0,65536],[361103360,83492864,83492864,16,-1,0,65536]]]` vs `[[[357826560,83488768,83427328,22,-1,0,65536],[361103360,83492864,83492864,16,-1,0,65536]],[[357826560,83488768,83427328,22,-1,0,65536],[361103360,83492864,83492864,16,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[11,11]` vs `[13,13]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-16-01 (2025/16/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-16-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[35389440,20574208,20574208,23,-1,0,65536]],[[35389440,20574208,20574208,23,-1,0,65536]]]` vs `[[[35389440,20574208,20512768,23,-1,0,65536]],[[35389440,20574208,20512768,23,-1,0,65536]]]`.
- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[24102688,20576256,0,2,0,0,65536],[29017888,20578304,0,2,-1,0,65536]],[[24102688,20576256,0,2,0,0,65536],[29017888,20578304,0,2,-1,0,65536]]]` vs `[[[24102544,20576256,0,2,0,0,65536],[29017744,20578304,0,2,-1,0,65536]],[[24102544,20576256,0,2,0,0,65536],[29017744,20578304,0,2,-1,0,65536]]]`.
- Repeatable difference in `eDove_22` (`count.22`) at offset 6, world frame 43. Controls and restores `[6,6]` vs `[5,5]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-16-04 (2025/16/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-16-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[97583104,20903936,20903936,16,-1,0,65536]],[[97583104,20903936,20903936,16,-1,0,65536]]]` vs `[[[97583104,20903936,20840448,16,-1,0,65536]],[[97583104,20903936,20840448,16,-1,0,65536]]]`.
- Repeatable difference in `eSlig_88` (`alive.88`) at offset 0, world frame 37. Controls and restores `[[[89573152,20905984,0,2,-1,0,65536]],[[89573152,20905984,0,2,-1,0,65536]]]` vs `[[[89573008,20905984,0,2,-1,0,65536]],[[89573008,20905984,0,2,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-16-06 (2025/16/6)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-16-06/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[366018560,20574208,20574208,23,-1,0,65536]],[[366018560,20574208,20574208,23,-1,0,65536]]]` vs `[[[366018560,20574208,20512768,23,-1,0,65536]],[[366018560,20574208,20512768,23,-1,0,65536]]]`.
- Repeatable difference in `eSlig_88` (`alive.88`) at offset 33, world frame 70. Controls and restores `[[[362195624,20576256,0,2,0,0,65536]],[[362195624,20576256,0,2,0,0,65536]]]` vs `[[[362195624,20576256,0,2,-1,0,65536]],[[362195624,20576256,0,2,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-16-07 (2025/16/7)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-16-07/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[13,13]` vs `[19,19]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-16-08 (2025/16/8)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-16-08/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[429850624,52164608,52164608,16,-1,0,65536]],[[429850624,52164608,52164608,16,-1,0,65536]]]` vs `[[[429850624,52164608,52101120,16,-1,0,65536]],[[429850624,52164608,52101120,16,-1,0,65536]]]`.
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[7,7]` vs `[13,13]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-16-09 (2025/16/9)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-16-09/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[10,10]` vs `[16,16]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-16-10 (2025/16/10)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-16-10/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores Full arrays in the case results and observations..
- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[10,10]` vs `[13,13]`.
- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[4,4]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-18-03 (2025/18/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-18-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[297271296,20508672,20508672,23,-1,0,65536]],[[297271296,20508672,20508672,23,-1,0,65536]]]` vs `[[[297271296,20508672,20447232,23,-1,0,65536]],[[297271296,20508672,20447232,23,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-18-04 (2025/18/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-18-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSlog_89` (`alive.89`) at offset 8, world frame 45. Controls and restores `[[[379650048,20643840,0,6,-1,0,65536]],[[379650048,20643840,0,6,-1,0,65536]]]` vs `[[[379650048,20643840,0,0,-1,0,65536]],[[379650048,20643840,0,0,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-18-06 (2025/18/6)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-18-06/attempt-2>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 23, world frame 60. Controls and restores `[0,0]` vs `[1,1]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-18-07 (2025/18/7)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-18-07/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eMudokon_75` (`alive.75`) at offset 0, world frame 37. Controls and restores `[[[564068352,20574208,20574208,23,-1,0,65536]],[[564068352,20574208,20574208,23,-1,0,65536]]]` vs `[[[564068352,20574208,20512768,23,-1,0,65536]],[[564068352,20574208,20512768,23,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-18-10 (2025/18/10)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-18-10/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `ePossessionFlicker_46` (`count.46`) at offset 0, world frame 37. Controls and restores `[1,1]` vs `[0,0]`.
- Repeatable difference in `eParticle_93` (`count.93`) at offset 0, world frame 37. Controls and restores `[4,4]` vs `[1,1]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-18-11 (2025/18/11)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-18-11/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eSnoozParticle_87` (`count.87`) at offset 0, world frame 37. Controls and restores `[2,2]` vs `[0,0]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2025-20-02 (2025/20/2)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-20-02/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eTimedMine_8` (`alive.8`) at offset 0, world frame 37. Controls and restores `[[[30126080,73314304,0,0,0,0,65536]],[[30126080,73314304,0,0,0,0,65536]]]` vs `[[[30126080,73307136,0,0,0,0,65536]],[[30126080,73307136,0,0,0,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2026-09-01 (2026/9/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2026-09-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[9,9]` vs `[8,8]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2026-09-03 (2026/9/3)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2026-09-03/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eParamite_62` (`alive.62`) at offset 0, world frame 37. Controls and restores `[[[239366222,145424384,0,3,-1,3,65536],[244281422,145420288,0,3,18,3,65536]],[[239366222,145424384,0,3,-1,3,65536],[244281422,145420288,0,3,18,3,65536]]]` vs `[[[239366072,145424384,0,3,-1,3,65536],[244281272,145420288,0,3,18,3,65536]],[[239366072,145424384,0,3,-1,3,65536],[244281272,145420288,0,3,18,3,65536]]]`.

### 2026-09-04 (2026/9/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2026-09-04/attempt-2>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[9,9]` vs `[12,12]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2026-09-05 (2026/9/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2026-09-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[11,11]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2026-09-08 (2026/9/8)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2026-09-08/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[5,5]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2026-09-12 (2026/9/12)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2026-09-12/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[12,12]` vs `[17,17]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2026-09-13 (2026/9/13)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2026-09-13/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[4,4]` vs `[3,3]`.

### 2027-11-01 (2027/11/1)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2027-11-01/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[11,11]` vs `[8,8]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2027-11-04 (2027/11/4)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2027-11-04/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[10,10]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2027-11-05 (2027/11/5)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2027-11-05/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[8,8]` vs `[10,10]`.

### 2027-11-07 (2027/11/7)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2027-11-07/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[6,6]` vs `[5,5]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2027-11-10 (2027/11/10)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2027-11-10/attempt-2>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eScrab_77` (`alive.77`) at offset 0, world frame 37. Controls and restores `[[[426573824,52488704,0,10,-1,0,65536]],[[426573824,52488704,0,10,-1,0,65536]]]` vs `[[[426573824,52488704,0,20,-1,0,65536]],[[426573824,52488704,0,20,-1,0,65536]]]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2027-11-11 (2027/11/11)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2027-11-11/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[9,9]` vs `[8,8]`.
- Pixel digest differences begin at capture offset 3. Compare retained BMPs.

### 2027-11-12 (2027/11/12)

Differences. [Scenario, fixture and recordings](<../../../build/playtests/campaign-temples/evidence/2027-11-12/attempt-1>)

Anchor frame 37. Control pump 46, restored pump 69, rewind pump 64.

- Repeatable difference in `eNone_0` (`count.0`) at offset 0, world frame 37. Controls and restores `[3,3]` vs `[2,2]`.

## Capture-only differences

These captures need visual review before assigning gameplay impact.

- New Game ordinary-rupturefarms-gate-v3 camera 2, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-real-opening-v2/ordinary-rupturefarms-gate-v3/2>)
- New Game ordinary-rupturefarms-gate-v3 camera 10, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-real-opening-v2/ordinary-rupturefarms-gate-v3/10>)
- New Game ordinary-rupturefarms-gate-v3 camera 9, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-real-opening-v3/ordinary-rupturefarms-gate-v3/9>)
- 2016-15-02, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-opening/evidence/2016-15-02/attempt-1>)
- 2016-15-06, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-opening/evidence/2016-15-06/attempt-1>)
- 2016-15-08, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-opening/evidence/2016-15-08/attempt-1>)
- 2016-15-09, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-opening/evidence/2016-15-09/attempt-1>)
- 2016-15-10, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-opening/evidence/2016-15-10/attempt-1>)
- 2016-16-02, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-opening/evidence/2016-16-02/attempt-1>)
- 2016-16-03, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-opening/evidence/2016-16-03/attempt-1>)
- 2016-16-05, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-opening/evidence/2016-16-05/attempt-1>)
- 2016-16-06, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-opening/evidence/2016-16-06/attempt-1>)
- 2016-18-01, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-opening/evidence/2016-18-01/attempt-1>)
- 2016-18-02, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-opening/evidence/2016-18-02/attempt-1>)
- 2016-18-04, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-opening/evidence/2016-18-04/attempt-1>)
- 2016-18-07, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-opening/evidence/2016-18-07/attempt-1>)
- 2016-18-09, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-opening/evidence/2016-18-09/attempt-1>)
- 2016-18-20, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-opening/evidence/2016-18-20/attempt-1>)
- 2016-19-01, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-opening/evidence/2016-19-01/attempt-1>)
- 2016-19-02, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-opening/evidence/2016-19-02/attempt-1>)
- 2016-19-03, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-opening/evidence/2016-19-03/attempt-1>)
- 2016-20-01, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-opening/evidence/2016-20-01/attempt-1>)
- 2016-20-02, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-opening/evidence/2016-20-02/attempt-1>)
- 2020-01-07, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-yards/desktop/evidence/2020-01-07/attempt-1>)
- 2020-03-02, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-yards/desktop/evidence/2020-03-02/attempt-1>)
- 2020-03-06, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-yards/desktop/evidence/2020-03-06/attempt-1>)
- 2020-06-03, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-yards/desktop/evidence/2020-06-03/attempt-2>)
- 2020-06-06, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-yards/desktop/evidence/2020-06-06/attempt-1>)
- 2020-06-09, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-yards/desktop/evidence/2020-06-09/attempt-1>)
- 2020-06-10, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-yards/desktop/evidence/2020-06-10/attempt-1>)
- 2020-06-11, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-yards/desktop/evidence/2020-06-11/attempt-1>)
- 2021-02-01, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-yards/desktop/evidence/2021-02-01/attempt-1>)
- 2021-02-04, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-yards/desktop/evidence/2021-02-04/attempt-1>)
- 2021-03-02, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-yards/desktop/evidence/2021-03-02/attempt-1>)
- 2021-04-04, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-yards/desktop/evidence/2021-04-04/attempt-1>)
- 2021-04-05, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-yards/desktop/evidence/2021-04-05/attempt-1>)
- 2017-01-04, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-monsaic/evidence/2017-01-04/attempt-1>)
- 2017-01-07, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-monsaic/evidence/2017-01-07/attempt-1>)
- 2017-01-10, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-monsaic/evidence/2017-01-10/attempt-1>)
- 2017-02-02, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-monsaic/evidence/2017-02-02/attempt-1>)
- 2017-02-06, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-monsaic/evidence/2017-02-06/attempt-1>)
- 2017-05-01, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-monsaic/evidence/2017-05-01/attempt-1>)
- 2017-05-03, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-monsaic/evidence/2017-05-03/attempt-1>)
- 2017-06-02, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-monsaic/evidence/2017-06-02/attempt-1>)
- 2017-06-07, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-monsaic/evidence/2017-06-07/attempt-1>)
- 2018-01-02, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2018-01-02/attempt-1>)
- 2018-02-02, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2018-02-02/attempt-1>)
- 2018-02-06, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2018-02-06/attempt-1>)
- 2018-02-07, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2018-02-07/attempt-1>)
- 2018-05-03, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2018-05-03/attempt-1>)
- 2018-05-04, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2018-05-04/attempt-1>)
- 2019/1/5 airborne entry, offset 0. [Matched capture pairs](<../../../build/playtests/campaign-temples/air-probes-retry/2019-01-05>)
- 2019-02-01, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2019-02-01/attempt-1>)
- 2019-02-15, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2019-02-15/attempt-1>)
- 2019-03-02, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2019-03-02/attempt-1>)
- 2019-06-01, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2019-06-01/attempt-1>)
- 2019-06-03, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2019-06-03/attempt-1>)
- 2019-06-07, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2019-06-07/attempt-1>)
- 2019-07-03, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2019-07-03/attempt-1>)
- 2022-02-02, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2022-02-02/attempt-1>)
- 2022-04-02, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2022-04-02/attempt-1>)
- 2022-04-08, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2022-04-08/attempt-1>)
- 2022-04-10, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2022-04-10/attempt-1>)
- 2022-06-06, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2022-06-06/attempt-1>)
- 2022-07-11, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2022-07-11/attempt-1>)
- 2022-07-18, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2022-07-18/attempt-1>)
- 2022-08-04, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2022-08-04/attempt-1>)
- 2022-08-05, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2022-08-05/attempt-1>)
- 2022-08-06, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2022-08-06/attempt-1>)
- 2023-01-06, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2023-01-06/attempt-1>)
- 2023-06-09, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2023-06-09/attempt-1>)
- 2023-08-07, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2023-08-07/attempt-1>)
- 2027-11-08, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-temples/evidence/2027-11-08/attempt-1>)
- 2025-01-02, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-01-02/attempt-1>)
- 2025-01-03, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-01-03/attempt-1>)
- 2025-01-04, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-01-04/attempt-1>)
- 2025-01-05, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-01-05/attempt-1>)
- 2025-02-04, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-02-04/attempt-1>)
- 2025-02-06, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-02-06/attempt-1>)
- 2025-03-01, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-03-01/attempt-1>)
- 2025-03-02, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-03-02/attempt-1>)
- 2025-03-04, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-03-04/attempt-1>)
- 2025-10-02, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-10-02/attempt-1>)
- 2025-10-03, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-10-03/attempt-1>)
- 2025-10-04, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-10-04/attempt-1>)
- 2025-15-06, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-06/attempt-1>)
- 2025-15-08, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-08/attempt-1>)
- 2025-16-03, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-16-03/attempt-1>)
- 2025-16-05, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-16-05/attempt-1>)
- 2025-18-01, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-18-01/attempt-1>)
- 2025-18-02, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-18-02/attempt-1>)
- 2025-18-05, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-18-05/attempt-1>)
- 2025-18-09, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-18-09/attempt-1>)
- 2025-19-01, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-19-01/attempt-1>)
- 2025-19-02, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-19-02/attempt-1>)
- 2025-20-01, offset 3. [Matched capture pairs](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-20-01/attempt-1>)

## Per-camera inventory

### RuptureFarms

[Inventory, build hashes and detailed outcomes](<../../../build/playtests/campaign-opening/coverage.json>)

| Level/path/camera | Result | Evidence |
|---|---|---|
| 2016/15/1 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-15-01/attempt-1>) |
| 2016/15/2 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-15-02/attempt-1>) |
| 2016/15/3 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-15-03/attempt-1>) |
| 2016/15/4 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-15-04/attempt-1>) |
| 2016/15/5 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-15-05/attempt-1>) |
| 2016/15/6 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-15-06/attempt-1>) |
| 2016/15/7 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-15-07/attempt-1>) |
| 2016/15/8 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-15-08/attempt-1>) |
| 2016/15/9 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-15-09/attempt-1>) |
| 2016/15/10 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-15-10/attempt-1>) |
| 2016/15/11 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-15-11/attempt-1>) |
| 2016/15/12 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-15-12/attempt-1>) |
| 2016/15/13 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-15-13/attempt-1>) |
| 2016/15/14 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-15-14/attempt-1>) |
| 2016/15/15 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-15-15/attempt-1>) |
| 2016/15/16 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-15-16/attempt-1>) |
| 2016/15/17 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-15-17/attempt-1>) |
| 2016/15/18 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-15-18/attempt-1>) |
| 2016/15/19 | matched | [Case](<../../../build/playtests/campaign-opening-air-v3/evidence/2016-15-19/ending-art>) |
| 2016/15/20 | matched | [Case](<../../../build/playtests/campaign-opening-air-v3/evidence/2016-15-20/ending-art>) |
| 2016/16/1 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-16-01/attempt-1>) |
| 2016/16/2 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-16-02/attempt-1>) |
| 2016/16/3 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-16-03/attempt-1>) |
| 2016/16/4 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-16-04/attempt-1>) |
| 2016/16/5 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-16-05/attempt-1>) |
| 2016/16/6 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-16-06/attempt-1>) |
| 2016/16/7 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-16-07/attempt-1>) |
| 2016/16/9 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-16-09/attempt-1>) |
| 2016/16/10 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-16-10/attempt-1>) |
| 2016/18/1 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-18-01/attempt-1>) |
| 2016/18/2 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-18-02/attempt-1>) |
| 2016/18/3 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-18-03/attempt-1>) |
| 2016/18/4 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-18-04/attempt-1>) |
| 2016/18/5 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-18-05/attempt-1>) |
| 2016/18/6 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-18-06/attempt-1>) |
| 2016/18/7 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-18-07/attempt-1>) |
| 2016/18/9 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-18-09/attempt-1>) |
| 2016/18/10 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-18-10/attempt-1>) |
| 2016/18/11 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-18-11/attempt-1>) |
| 2016/18/20 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-18-20/attempt-1>) |
| 2016/19/1 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-19-01/attempt-1>) |
| 2016/19/2 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-19-02/attempt-1>) |
| 2016/19/3 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-19-03/attempt-1>) |
| 2016/20/1 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-20-01/attempt-1>) |
| 2016/20/2 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-20-02/attempt-1>) |
| 2016/20/3 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-20-03/attempt-1>) |
| 2016/20/4 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-20-04/attempt-1>) |
| 2016/20/5 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-20-05/attempt-1>) |
| 2016/20/6 | differences | [Case](<../../../build/playtests/campaign-opening/evidence/2016-20-06/attempt-1>) |

### Stockyards and Free-fire Zone

[Inventory, build hashes and detailed outcomes](<../../../build/playtests/campaign-yards/desktop/coverage.json>)

| Level/path/camera | Result | Evidence |
|---|---|---|
| 2020/1/1 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-01-01/attempt-1>) |
| 2020/1/2 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-01-02/attempt-1>) |
| 2020/1/3 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-01-03/attempt-1>) |
| 2020/1/4 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-01-04/attempt-1>) |
| 2020/1/5 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-01-05/attempt-1>) |
| 2020/1/6 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-01-06/attempt-1>) |
| 2020/1/7 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-01-07/attempt-1>) |
| 2020/1/8 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-01-08/attempt-1>) |
| 2020/1/9 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-01-09/attempt-1>) |
| 2020/2/1 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-02-01/attempt-1>) |
| 2020/2/2 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-02-02/attempt-1>) |
| 2020/2/3 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-02-03/attempt-1>) |
| 2020/2/4 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-02-04/attempt-1>) |
| 2020/2/5 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-02-05/attempt-1>) |
| 2020/2/6 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-02-06/attempt-1>) |
| 2020/2/7 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-02-07/attempt-1>) |
| 2020/2/8 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-02-08/attempt-1>) |
| 2020/2/9 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-02-09/attempt-1>) |
| 2020/2/10 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-02-10/attempt-1>) |
| 2020/3/1 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-03-01/attempt-1>) |
| 2020/3/2 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-03-02/attempt-1>) |
| 2020/3/3 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-03-03/attempt-1>) |
| 2020/3/4 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-03-04/attempt-1>) |
| 2020/3/5 | matched | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-03-05/attempt-1>) |
| 2020/3/6 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-03-06/attempt-1>) |
| 2020/3/7 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-03-07/attempt-1>) |
| 2020/3/8 | matched | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-03-08/attempt-1>) |
| 2020/4/1 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-01/attempt-1>) |
| 2020/4/2 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-02/attempt-1>) |
| 2020/4/3 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-03/attempt-1>) |
| 2020/4/4 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-04/attempt-1>) |
| 2020/4/5 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-05/attempt-1>) |
| 2020/4/6 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-06/attempt-1>) |
| 2020/4/7 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-07/attempt-1>) |
| 2020/4/8 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-08/attempt-1>) |
| 2020/4/9 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-09/attempt-1>) |
| 2020/4/10 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-10/attempt-1>) |
| 2020/4/11 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-11/attempt-1>) |
| 2020/4/12 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-12/attempt-1>) |
| 2020/4/13 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-13/attempt-1>) |
| 2020/4/14 | matched | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-04-14/attempt-1>) |
| 2020/6/1 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-06-01/attempt-1>) |
| 2020/6/2 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-06-02/attempt-1>) |
| 2020/6/3 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-06-03/attempt-2>) |
| 2020/6/4 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-06-04/attempt-1>) |
| 2020/6/5 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-06-05/attempt-2>) |
| 2020/6/6 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-06-06/attempt-1>) |
| 2020/6/7 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-06-07/attempt-1>) |
| 2020/6/8 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-06-08/attempt-2>) |
| 2020/6/9 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-06-09/attempt-1>) |
| 2020/6/10 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-06-10/attempt-1>) |
| 2020/6/11 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2020-06-11/attempt-1>) |
| 2021/2/1 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2021-02-01/attempt-1>) |
| 2021/2/2 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2021-02-02/attempt-1>) |
| 2021/2/3 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2021-02-03/attempt-1>) |
| 2021/2/4 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2021-02-04/attempt-1>) |
| 2021/3/1 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2021-03-01/attempt-1>) |
| 2021/3/2 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2021-03-02/attempt-1>) |
| 2021/3/3 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2021-03-03/attempt-1>) |
| 2021/3/4 | matched | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2021-03-04/attempt-1>) |
| 2021/3/5 | matched | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2021-03-05/attempt-1>) |
| 2021/3/6 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2021-03-06/attempt-1>) |
| 2021/4/1 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2021-04-01/attempt-1>) |
| 2021/4/2 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2021-04-02/attempt-1>) |
| 2021/4/3 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2021-04-03/attempt-1>) |
| 2021/4/4 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2021-04-04/attempt-1>) |
| 2021/4/5 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2021-04-05/attempt-1>) |
| 2021/4/6 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2021-04-06/attempt-1>) |
| 2021/4/7 | differences | [Case](<../../../build/playtests/campaign-yards/desktop/evidence/2021-04-07/attempt-1>) |

### Monsaic Lines

[Inventory, build hashes and detailed outcomes](<../../../build/playtests/campaign-monsaic/coverage.json>)

| Level/path/camera | Result | Evidence |
|---|---|---|
| 2017/1/1 | matched | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-01-01/attempt-1>) |
| 2017/1/2 | differences | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-01-02/attempt-1>) |
| 2017/1/3 | differences | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-01-03/attempt-1>) |
| 2017/1/4 | differences | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-01-04/attempt-1>) |
| 2017/1/7 | differences | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-01-07/attempt-1>) |
| 2017/1/8 | matched | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-01-08/attempt-1>) |
| 2017/1/9 | differences | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-01-09/attempt-1>) |
| 2017/1/10 | differences | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-01-10/attempt-1>) |
| 2017/1/11 | differences | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-01-11/attempt-1>) |
| 2017/1/12 | matched | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-01-12/attempt-1>) |
| 2017/1/14 | matched | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-01-14/attempt-1>) |
| 2017/1/15 | matched | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-01-15/attempt-1>) |
| 2017/1/16 | differences | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-01-16/attempt-1>) |
| 2017/1/17 | matched | [Case](<../../../build/playtests/campaign-opening-air-v3/evidence/2017-01-17/ending-art>) |
| 2017/1/18 | matched | [Case](<../../../build/playtests/campaign-opening-air-v3/evidence/2017-01-18/ending-art>) |
| 2017/1/19 | matched | [Case](<../../../build/playtests/campaign-opening-air-v3/evidence/2017-01-19/ending-art>) |
| 2017/1/20 | matched | [Case](<../../../build/playtests/campaign-opening-air-v3/evidence/2017-01-20/ending-art>) |
| 2017/1/21 | matched | [Case](<../../../build/playtests/campaign-opening-air-v3/evidence/2017-01-21/ending-art>) |
| 2017/2/1 | matched | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-02-01/attempt-1>) |
| 2017/2/2 | differences | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-02-02/attempt-1>) |
| 2017/2/3 | differences | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-02-03/attempt-1>) |
| 2017/2/4 | matched | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-02-04/attempt-1>) |
| 2017/2/5 | differences | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-02-05/attempt-1>) |
| 2017/2/6 | differences | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-02-06/attempt-1>) |
| 2017/2/7 | differences | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-02-07/attempt-1>) |
| 2017/2/8 | matched | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-02-08/attempt-1>) |
| 2017/2/9 | differences | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-02-09/attempt-1>) |
| 2017/2/10 | differences | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-02-10/attempt-1>) |
| 2017/2/11 | matched | [Case](<../../../build/playtests/campaign-opening-air-v3/evidence/2017-02-11/ending-art>) |
| 2017/2/12 | matched | [Case](<../../../build/playtests/campaign-opening-air-v3/evidence/2017-02-12/ending-art>) |
| 2017/2/13 | matched | [Case](<../../../build/playtests/campaign-opening-air-v3/evidence/2017-02-13/ending-art>) |
| 2017/3/1 | matched | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-03-01/attempt-1>) |
| 2017/3/2 | differences | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-03-02/attempt-1>) |
| 2017/3/3 | matched | [Case](<../../../build/playtests/campaign-opening-air-v3/evidence/2017-03-03/ending-art>) |
| 2017/5/1 | differences | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-05-01/attempt-1>) |
| 2017/5/2 | matched | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-05-02/attempt-1>) |
| 2017/5/3 | differences | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-05-03/attempt-1>) |
| 2017/5/4 | differences | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-05-04/attempt-1>) |
| 2017/6/1 | matched | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-06-01/attempt-1>) |
| 2017/6/2 | differences | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-06-02/attempt-1>) |
| 2017/6/5 | matched | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-06-05/attempt-1>) |
| 2017/6/6 | differences | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-06-06/attempt-1>) |
| 2017/6/7 | differences | [Case](<../../../build/playtests/campaign-monsaic/evidence/2017-06-07/attempt-1>) |
| 2017/6/8 | matched | [Case](<../../../build/playtests/campaign-opening-air-v3/evidence/2017-06-08/ending-art>) |
| 2017/6/9 | matched | [Case](<../../../build/playtests/campaign-opening-air-v3/evidence/2017-06-09/ending-art>) |

### Paramonia and Scrabania

[Inventory, build hashes and detailed outcomes](<../../../build/playtests/campaign-temples/coverage.json>)

| Level/path/camera | Result | Evidence |
|---|---|---|
| 2018/1/1 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2018-01-01/attempt-1>) |
| 2018/1/2 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2018-01-02/attempt-1>) |
| 2018/1/3 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2018-01-03/attempt-1>) |
| 2018/1/4 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2018-01-04/attempt-1>) |
| 2018/1/5 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2018-01-05/attempt-1>) |
| 2018/1/6 | matched | [Case](<../../../build/playtests/campaign-temples/air-probes-retry/2018-01-06>) |
| 2018/2/1 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2018-02-01/attempt-1>) |
| 2018/2/2 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2018-02-02/attempt-1>) |
| 2018/2/3 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2018-02-03/attempt-1>) |
| 2018/2/4 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2018-02-04/attempt-1>) |
| 2018/2/5 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2018-02-05/attempt-1>) |
| 2018/2/6 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2018-02-06/attempt-1>) |
| 2018/2/7 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2018-02-07/attempt-1>) |
| 2018/2/8 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2018-02-08/attempt-1>) |
| 2018/5/1 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2018-05-01/attempt-1>) |
| 2018/5/2 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2018-05-02/attempt-1>) |
| 2018/5/3 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2018-05-03/attempt-1>) |
| 2018/5/4 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2018-05-04/attempt-1>) |
| 2018/5/5 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2018-05-05/attempt-1>) |
| 2018/5/6 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2018-05-06/attempt-1>) |
| 2018/5/7 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2018-05-07/attempt-1>) |
| 2018/5/8 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2018-05-08/attempt-1>) |
| 2018/5/9 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2018-05-09/attempt-1>) |
| 2018/5/10 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2018-05-10/attempt-1>) |
| 2018/5/11 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2018-05-11/attempt-1>) |
| 2018/5/12 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2018-05-12/attempt-1>) |
| 2018/5/13 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2018-05-13/attempt-1>) |
| 2018/6/1 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2018-06-01/attempt-1>) |
| 2018/6/2 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2018-06-02/attempt-1>) |
| 2018/6/3 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2018-06-03/attempt-1>) |
| 2018/6/4 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2018-06-04/attempt-1>) |
| 2018/7/1 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2018-07-01/attempt-1>) |
| 2018/7/2 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2018-07-02/attempt-1>) |
| 2018/8/1 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2018-08-01/attempt-1>) |
| 2018/8/2 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2018-08-02/attempt-1>) |
| 2018/8/3 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2018-08-03/attempt-1>) |
| 2018/8/4 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2018-08-04/attempt-1>) |
| 2018/8/5 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2018-08-05/attempt-1>) |
| 2018/8/6 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2018-08-06/attempt-1>) |
| 2018/8/7 | matched | [Case](<../../../build/playtests/campaign-temples/air-probes-retry/2018-08-07>) |
| 2018/9/1 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2018-09-01/attempt-1>) |
| 2018/9/2 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2018-09-02/attempt-1>) |
| 2019/1/1 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2019-01-01/attempt-1>) |
| 2019/1/2 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-01-02/attempt-1>) |
| 2019/1/3 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-01-03/attempt-1>) |
| 2019/1/5 | differences | [Case](<../../../build/playtests/campaign-temples/air-probes-retry/2019-01-05>) |
| 2019/1/6 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2019-01-06/attempt-1>) |
| 2019/1/7 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-01-07/attempt-1>) |
| 2019/1/8 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-01-08/attempt-1>) |
| 2019/1/9 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-01-09/attempt-1>) |
| 2019/2/1 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-02-01/attempt-1>) |
| 2019/2/2 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-02-02/attempt-1>) |
| 2019/2/3 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-02-03/attempt-1>) |
| 2019/2/4 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-02-04/attempt-2>) |
| 2019/2/5 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-02-05/attempt-1>) |
| 2019/2/6 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-02-06/attempt-1>) |
| 2019/2/7 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-02-07/attempt-1>) |
| 2019/2/8 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-02-08/attempt-1>) |
| 2019/2/9 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-02-09/attempt-1>) |
| 2019/2/10 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-02-10/attempt-1>) |
| 2019/2/11 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2019-02-11/attempt-1>) |
| 2019/2/12 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-02-12/attempt-2>) |
| 2019/2/13 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2019-02-13/attempt-1>) |
| 2019/2/14 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-02-14/attempt-1>) |
| 2019/2/15 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-02-15/attempt-1>) |
| 2019/3/1 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2019-03-01/attempt-1>) |
| 2019/3/2 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-03-02/attempt-1>) |
| 2019/3/3 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-03-03/resume-34548/attempt-1>) |
| 2019/3/4 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-03-04/resume-34548/attempt-1>) |
| 2019/3/5 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-03-05/attempt-1>) |
| 2019/4/2 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-04-02/attempt-1>) |
| 2019/4/3 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2019-04-03/attempt-1>) |
| 2019/4/4 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-04-04/attempt-1>) |
| 2019/4/5 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-04-05/attempt-1>) |
| 2019/4/6 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-04-06/attempt-1>) |
| 2019/4/7 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-04-07/attempt-1>) |
| 2019/4/8 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-04-08/attempt-1>) |
| 2019/4/9 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2019-04-09/attempt-1>) |
| 2019/5/1 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2019-05-01/attempt-1>) |
| 2019/5/2 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-05-02/attempt-1>) |
| 2019/5/3 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2019-05-03/attempt-1>) |
| 2019/5/4 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-05-04/attempt-1>) |
| 2019/5/7 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-05-07/attempt-1>) |
| 2019/6/1 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-06-01/attempt-1>) |
| 2019/6/2 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2019-06-02/attempt-1>) |
| 2019/6/3 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-06-03/attempt-1>) |
| 2019/6/4 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2019-06-04/attempt-1>) |
| 2019/6/5 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-06-05/attempt-1>) |
| 2019/6/6 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-06-06/attempt-1>) |
| 2019/6/7 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-06-07/attempt-1>) |
| 2019/7/1 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2019-07-01/attempt-1>) |
| 2019/7/2 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2019-07-02/attempt-1>) |
| 2019/7/3 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-07-03/attempt-1>) |
| 2019/7/4 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-07-04/attempt-1>) |
| 2019/7/5 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2019-07-05/attempt-1>) |
| 2019/8/1 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2019-08-01/attempt-1>) |
| 2019/8/2 | matched | [Case](<../../../build/playtests/campaign-temples/air-probes-retry/2019-08-02>) |
| 2019/8/3 | matched | [Case](<../../../build/playtests/campaign-temples/air-probes-retry/2019-08-03>) |
| 2019/8/4 | matched | [Case](<../../../build/playtests/campaign-temples/air-probes-retry/2019-08-04>) |
| 2022/1/1 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-01-01/attempt-1>) |
| 2022/1/2 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-01-02/attempt-1>) |
| 2022/1/3 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-01-03/attempt-1>) |
| 2022/1/4 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-01-04/attempt-1>) |
| 2022/1/5 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-01-05/attempt-1>) |
| 2022/1/6 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2022-01-06/attempt-1>) |
| 2022/1/7 | matched | [Case](<../../../build/playtests/campaign-temples/air-probes-retry/2022-01-07>) |
| 2022/2/1 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2022-02-01/attempt-1>) |
| 2022/2/2 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-02-02/attempt-1>) |
| 2022/2/3 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2022-02-03/attempt-1>) |
| 2022/2/4 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-02-04/attempt-1>) |
| 2022/2/5 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2022-02-05/attempt-1>) |
| 2022/2/6 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-02-06/attempt-1>) |
| 2022/3/1 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-03-01/attempt-1>) |
| 2022/3/2 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-03-02/attempt-1>) |
| 2022/3/3 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-03-03/attempt-1>) |
| 2022/3/4 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2022-03-04/attempt-1>) |
| 2022/4/1 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2022-04-01/attempt-1>) |
| 2022/4/2 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-04-02/attempt-1>) |
| 2022/4/3 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-04-03/attempt-1>) |
| 2022/4/8 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-04-08/attempt-1>) |
| 2022/4/9 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2022-04-09/attempt-1>) |
| 2022/4/10 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-04-10/attempt-1>) |
| 2022/4/11 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-04-11/attempt-1>) |
| 2022/4/12 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-04-12/attempt-1>) |
| 2022/4/13 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2022-04-13/attempt-1>) |
| 2022/4/14 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2022-04-14/attempt-1>) |
| 2022/6/1 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-06-01/attempt-1>) |
| 2022/6/2 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-06-02/attempt-1>) |
| 2022/6/4 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2022-06-04/attempt-1>) |
| 2022/6/5 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2022-06-05/attempt-1>) |
| 2022/6/6 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-06-06/attempt-1>) |
| 2022/6/7 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2022-06-07/attempt-1>) |
| 2022/6/8 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-06-08/attempt-1>) |
| 2022/6/9 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-06-09/attempt-1>) |
| 2022/6/10 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-06-10/attempt-1>) |
| 2022/7/1 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2022-07-01/attempt-1>) |
| 2022/7/9 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-07-09/attempt-1>) |
| 2022/7/10 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-07-10/attempt-1>) |
| 2022/7/11 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-07-11/attempt-1>) |
| 2022/7/12 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-07-12/attempt-1>) |
| 2022/7/13 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2022-07-13/attempt-1>) |
| 2022/7/14 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-07-14/attempt-1>) |
| 2022/7/15 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-07-15/attempt-1>) |
| 2022/7/16 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-07-16/attempt-1>) |
| 2022/7/17 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-07-17/attempt-1>) |
| 2022/7/18 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-07-18/attempt-1>) |
| 2022/8/1 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-08-01/attempt-1>) |
| 2022/8/2 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-08-02/attempt-1>) |
| 2022/8/3 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2022-08-03/attempt-1>) |
| 2022/8/4 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-08-04/attempt-1>) |
| 2022/8/5 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-08-05/attempt-1>) |
| 2022/8/6 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-08-06/attempt-1>) |
| 2022/9/2 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-09-02/attempt-1>) |
| 2022/9/3 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-09-03/attempt-1>) |
| 2022/9/4 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-09-04/attempt-1>) |
| 2022/9/5 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-09-05/attempt-1>) |
| 2022/9/6 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-09-06/attempt-1>) |
| 2022/9/7 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2022-09-07/attempt-1>) |
| 2022/9/8 | matched | [Case](<../../../build/playtests/campaign-temples/air-probes-retry/2022-09-08>) |
| 2023/1/1 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-01-01/attempt-1>) |
| 2023/1/2 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-01-02/attempt-1>) |
| 2023/1/3 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-01-03/attempt-1>) |
| 2023/1/4 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-01-04/attempt-1>) |
| 2023/1/5 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-01-05/attempt-1>) |
| 2023/1/6 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-01-06/attempt-1>) |
| 2023/1/7 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-01-07/attempt-1>) |
| 2023/1/8 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-01-08/attempt-1>) |
| 2023/2/1 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-02-01/attempt-1>) |
| 2023/2/2 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-02-02/attempt-2>) |
| 2023/2/3 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2023-02-03/attempt-2>) |
| 2023/2/4 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-02-04/attempt-1>) |
| 2023/2/5 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-02-05/attempt-1>) |
| 2023/2/6 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-02-06/attempt-1>) |
| 2023/2/7 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2023-02-07/attempt-1>) |
| 2023/3/1 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-03-01/attempt-1>) |
| 2023/3/2 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-03-02/attempt-1>) |
| 2023/3/3 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-03-03/attempt-1>) |
| 2023/3/4 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-03-04/attempt-1>) |
| 2023/3/5 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-03-05/attempt-1>) |
| 2023/4/1 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-04-01/attempt-1>) |
| 2023/4/2 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2023-04-02/attempt-1>) |
| 2023/4/3 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-04-03/attempt-1>) |
| 2023/4/4 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2023-04-04/attempt-1>) |
| 2023/4/5 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-04-05/attempt-2>) |
| 2023/4/6 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2023-04-06/attempt-1>) |
| 2023/4/7 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-04-07/attempt-2>) |
| 2023/5/1 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2023-05-01/attempt-1>) |
| 2023/5/2 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-05-02/attempt-1>) |
| 2023/5/3 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2023-05-03/attempt-1>) |
| 2023/5/4 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2023-05-04/attempt-2>) |
| 2023/5/5 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2023-05-05/attempt-1>) |
| 2023/5/6 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2023-05-06/attempt-1>) |
| 2023/5/7 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-05-07/attempt-1>) |
| 2023/5/8 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-05-08/attempt-1>) |
| 2023/5/9 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2023-05-09/attempt-1>) |
| 2023/6/1 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-06-01/attempt-1>) |
| 2023/6/2 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-06-02/attempt-1>) |
| 2023/6/3 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-06-03/attempt-1>) |
| 2023/6/4 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-06-04/attempt-1>) |
| 2023/6/5 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-06-05/attempt-1>) |
| 2023/6/6 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-06-06/attempt-2>) |
| 2023/6/7 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2023-06-07/attempt-2>) |
| 2023/6/8 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2023-06-08/attempt-1>) |
| 2023/6/9 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-06-09/attempt-1>) |
| 2023/6/10 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-06-10/attempt-2>) |
| 2023/6/11 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-06-11/attempt-1>) |
| 2023/6/12 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-06-12/attempt-2>) |
| 2023/7/1 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-07-01/attempt-2>) |
| 2023/7/2 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2023-07-02/attempt-1>) |
| 2023/7/3 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2023-07-03/attempt-1>) |
| 2023/7/4 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2023-07-04/attempt-1>) |
| 2023/7/5 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-07-05/attempt-1>) |
| 2023/7/6 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-07-06/attempt-1>) |
| 2023/8/1 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2023-08-01/attempt-1>) |
| 2023/8/2 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2023-08-02/attempt-2>) |
| 2023/8/3 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2023-08-03/attempt-1>) |
| 2023/8/4 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-08-04/attempt-1>) |
| 2023/8/5 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2023-08-05/attempt-2>) |
| 2023/8/6 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2023-08-06/attempt-1>) |
| 2023/8/7 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-08-07/attempt-1>) |
| 2023/8/8 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-08-08/attempt-1>) |
| 2023/8/9 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2023-08-09/attempt-1>) |
| 2023/9/1 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-09-01/attempt-1>) |
| 2023/9/2 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-09-02/attempt-1>) |
| 2023/9/3 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-09-03/attempt-1>) |
| 2023/9/4 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-09-04/attempt-1>) |
| 2023/9/5 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-09-05/attempt-1>) |
| 2023/10/1 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2023-10-01/attempt-1>) |
| 2023/10/2 | matched | [Case](<../../../build/playtests/campaign-temples/air-probes-retry/2023-10-02>) |
| 2023/10/3 | matched | [Case](<../../../build/playtests/campaign-temples/air-probes-retry/2023-10-03>) |
| 2023/10/4 | matched | [Case](<../../../build/playtests/campaign-temples/air-probes-retry/2023-10-04>) |
| 2026/9/1 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2026-09-01/attempt-1>) |
| 2026/9/2 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2026-09-02/attempt-2>) |
| 2026/9/3 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2026-09-03/attempt-1>) |
| 2026/9/4 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2026-09-04/attempt-2>) |
| 2026/9/5 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2026-09-05/attempt-1>) |
| 2026/9/6 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2026-09-06/attempt-1>) |
| 2026/9/7 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2026-09-07/attempt-1>) |
| 2026/9/8 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2026-09-08/attempt-1>) |
| 2026/9/9 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2026-09-09/attempt-1>) |
| 2026/9/10 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2026-09-10/attempt-1>) |
| 2026/9/11 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2026-09-11/attempt-2>) |
| 2026/9/12 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2026-09-12/attempt-1>) |
| 2026/9/13 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2026-09-13/attempt-1>) |
| 2027/11/1 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2027-11-01/attempt-1>) |
| 2027/11/2 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2027-11-02/attempt-1>) |
| 2027/11/3 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2027-11-03/attempt-1>) |
| 2027/11/4 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2027-11-04/attempt-1>) |
| 2027/11/5 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2027-11-05/attempt-1>) |
| 2027/11/6 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2027-11-06/attempt-1>) |
| 2027/11/7 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2027-11-07/attempt-1>) |
| 2027/11/8 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2027-11-08/attempt-1>) |
| 2027/11/9 | matched | [Case](<../../../build/playtests/campaign-temples/evidence/2027-11-09/attempt-1>) |
| 2027/11/10 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2027-11-10/attempt-2>) |
| 2027/11/11 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2027-11-11/attempt-1>) |
| 2027/11/12 | differences | [Case](<../../../build/playtests/campaign-temples/evidence/2027-11-12/attempt-1>) |

### Zulag 1 and Zulag 2

[Inventory, build hashes and detailed outcomes](<../../../build/playtests/campaign-zulags/run-2/coverage.json>)

| Level/path/camera | Result | Evidence |
|---|---|---|
| 2025/1/1 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-01-01/attempt-1>) |
| 2025/1/2 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-01-02/attempt-1>) |
| 2025/1/3 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-01-03/attempt-1>) |
| 2025/1/4 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-01-04/attempt-1>) |
| 2025/1/5 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-01-05/attempt-1>) |
| 2025/1/6 | matched | [Case](<../../../build/playtests/campaign-zulags/fallback/2025-01-06>) |
| 2025/1/7 | matched | [Case](<../../../build/playtests/campaign-zulags/fallback/2025-01-07>) |
| 2025/2/1 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-02-01/attempt-1>) |
| 2025/2/2 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-02-02/attempt-1>) |
| 2025/2/3 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-02-03/attempt-1>) |
| 2025/2/4 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-02-04/attempt-1>) |
| 2025/2/5 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-02-05/attempt-2>) |
| 2025/2/6 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-02-06/attempt-1>) |
| 2025/2/7 | matched | [Case](<../../../build/playtests/campaign-zulags/fallback/2025-02-07>) |
| 2025/2/8 | matched | [Case](<../../../build/playtests/campaign-zulags/fallback/2025-02-08>) |
| 2025/2/9 | matched | [Case](<../../../build/playtests/campaign-zulags/fallback/2025-02-09>) |
| 2025/3/1 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-03-01/attempt-1>) |
| 2025/3/2 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-03-02/attempt-1>) |
| 2025/3/3 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-03-03/attempt-1>) |
| 2025/3/4 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-03-04/attempt-1>) |
| 2025/3/5 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-03-05/attempt-1>) |
| 2025/10/1 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-10-01/attempt-1>) |
| 2025/10/2 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-10-02/attempt-1>) |
| 2025/10/3 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-10-03/attempt-1>) |
| 2025/10/4 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-10-04/attempt-1>) |
| 2025/10/5 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-10-05/attempt-1>) |
| 2025/10/6 | matched | [Case](<../../../build/playtests/campaign-zulags/fallback/2025-10-06>) |
| 2025/10/7 | matched | [Case](<../../../build/playtests/campaign-zulags/fallback/2025-10-07>) |
| 2025/15/1 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-01/attempt-1>) |
| 2025/15/2 | matched | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-02/attempt-1>) |
| 2025/15/3 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-03/attempt-1>) |
| 2025/15/4 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-04/attempt-1>) |
| 2025/15/5 | matched | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-05/attempt-1>) |
| 2025/15/6 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-06/attempt-1>) |
| 2025/15/7 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-07/attempt-1>) |
| 2025/15/8 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-08/attempt-1>) |
| 2025/15/9 | matched | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-09/attempt-1>) |
| 2025/15/10 | matched | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-10/attempt-1>) |
| 2025/15/11 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-11/attempt-1>) |
| 2025/15/12 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-12/attempt-1>) |
| 2025/15/13 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-13/attempt-1>) |
| 2025/15/14 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-14/attempt-1>) |
| 2025/15/15 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-15/attempt-1>) |
| 2025/15/16 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-16/attempt-1>) |
| 2025/15/17 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-17/attempt-1>) |
| 2025/15/18 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-15-18/attempt-1>) |
| 2025/16/1 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-16-01/attempt-1>) |
| 2025/16/2 | matched | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-16-02/attempt-1>) |
| 2025/16/3 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-16-03/attempt-1>) |
| 2025/16/4 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-16-04/attempt-1>) |
| 2025/16/5 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-16-05/attempt-1>) |
| 2025/16/6 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-16-06/attempt-1>) |
| 2025/16/7 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-16-07/attempt-1>) |
| 2025/16/8 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-16-08/attempt-1>) |
| 2025/16/9 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-16-09/attempt-1>) |
| 2025/16/10 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-16-10/attempt-1>) |
| 2025/18/1 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-18-01/attempt-1>) |
| 2025/18/2 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-18-02/attempt-1>) |
| 2025/18/3 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-18-03/attempt-1>) |
| 2025/18/4 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-18-04/attempt-1>) |
| 2025/18/5 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-18-05/attempt-1>) |
| 2025/18/6 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-18-06/attempt-2>) |
| 2025/18/7 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-18-07/attempt-1>) |
| 2025/18/9 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-18-09/attempt-1>) |
| 2025/18/10 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-18-10/attempt-1>) |
| 2025/18/11 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-18-11/attempt-1>) |
| 2025/19/1 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-19-01/attempt-1>) |
| 2025/19/2 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-19-02/attempt-1>) |
| 2025/19/3 | matched | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-19-03/attempt-1>) |
| 2025/19/4 | matched | [Case](<../../../build/playtests/campaign-zulags/fallback/2025-19-04>) |
| 2025/20/1 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-20-01/attempt-1>) |
| 2025/20/2 | differences | [Case](<../../../build/playtests/campaign-zulags/run-2/evidence/2025-20-02/attempt-1>) |
