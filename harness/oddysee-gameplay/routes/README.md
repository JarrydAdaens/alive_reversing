# Oddysee route corpus

The [gameplay harness milestone](../../../context/milestones/milestone-2.md#h3) defines the route contracts. A native segment records one played path and its expectations. Starts identify a fresh game or a disposable fixture. A source movie remains a reference until the native run passes its checks.

## Source register

| Objective | Reference | Native acceptance |
| --- | --- | --- |
| Ordinary completion | [Syonyx's walkthrough](https://gamefaqs.gamespot.com/ps/198224-oddworld-abes-oddysee/faqs/28795) and the [original manual](https://secure.cdn.us.playstation.com/manuals/classic/games/oddworld-abes-oddysee-manual-en.pdf) | Begin at New Game. Observe the escape, both temples and the return to RuptureFarms through the ending. |
| All rescues | [Samtastic’s 99-rescue movie](https://tasvideos.org/7048M) and [its author notes](https://tasvideos.org/10230S) | Reach the good ending with 99 rescues. Identify secret routes and replace emulator-only shortcuts with ordinary movement if needed. |
| Maximum casualties | [Samtastic and Dooty’s submission](https://tasvideos.org/10130S) | Establish the achievable casualty target on this build, compare game counters and observe the bad ending. |
| Speed-oriented | [GeekyLucii and MarkTheW0lf’s Any% guide](https://www.speedrun.com/abe1/guides/i8mes) | Run timing-sensitive transitions through the ending. Retain the exact routes, confirmed timings and any glitch dependencies. |
| Imperfect play | [JiroBoy’s recorded play](https://www.youtube.com/watch?v=P83okMrje9w) | Identify meaningful mistakes, deaths and retries from the chosen play session by timestamp, then preserve those behaviors in a native route. |

## Short BK2 adaptation

The two retained archives are PlayStation USA v1.0 power-on movies. The adapter reads the named controller columns and checks the game, emulator core and startup metadata. It maps the first 1,300 source frames to an approximate 30-pump-per-second native schedule. This probe maps Cross to Return for the title menu. It leaves the source archives intact and releases the held key at the native cutoff.

| Source | Core | Source frames | First Cross frame | Native input step | Nested BK2 SHA-256 |
| --- | --- | ---: | ---: | ---: | --- |
| 7048M | Octoshock | 228,636 | 957 | 479 | `ba3c40c7e812d8a3948e02e1befb341583649cb3f8af19883bc50e43a49051fb` |
| 10130S | Nymashock | 191,348 | 992 | 498 | `5f4190440c30007d7373c10df0105a0e4d0beed6efafdb254b7f22047c334381` |

```powershell
python -B harness/oddysee-gameplay/bk2_prefix.py '<retained movie.bk2>' '<new prefix.json>' --frames 1300
```

Native recording advances through its Windows startup and skips the introductory movies. The PlayStation source starts at console power-on and includes platform and cutscene time. The first directional input in each PlayStation movie is Right with R1. It occurs at frame 3,521 in 7048M and frame 3,620 in 10130S. The published movies can guide route authoring through ordinary native controls.

Both prefixes were captured at normal speed using the vanilla profile. The native menu first reported camera 1 at step 157 in both captures. Each mapped Return advanced to RuptureFarms path 15, camera 1, exactly 40 native pumps after its press. The checks used the native state trace. Source-platform timing and post-start movement remain unverified.

| Source | Native Return | RuptureFarms | End step | Native capture |
| --- | ---: | ---: | ---: | --- |
| 7048M | 479 | 519 | 655 | [Report](../runs/replay-1a2c3e7c76d84316a78b14047b1a8efb/report.json) |
| 10130S | 498 | 538 | 656 | [Report](../runs/replay-ba2a556dabca4b379f5687e45cfd73e5/report.json) |

The Windows Debug executable was `36933da0c81ec01ababf7965d0f76133bc697cf514f469c88d0acccc9a9cd5d9`.
The report hashes for 7048M and 10130S are
`dc4256bd1e0d36c1caf96709c833f72e0d95673823e9091ce0fe99d1274eba10` and
`70022c820e14ca5745bd720ba96bff92e42eb427036f72d3f7583856f4d53e0d`.

## Ordinary RuptureFarms entry

The [entry input script](ordinary-rupturefarms-entry-v1.json) starts from the game title. The route was authored from game framebuffer images and ordinary keyboard inputs. At the title's visible X prompt, the script chose Begin. It walked past the foreground barrel, followed the Packaging sign, used Up under the ledge indicated by the hoist signs, then continued to the first door. Earlier authoring attempts and their captures were retained locally.

The [playback expectations](ordinary-rupturefarms-entry-v1-expectations.json) verify the observed title and the three gameplay screens. Capture and three rendered playbacks matched those expectations and completed at step 920. The normal runs took 32.733 s and 32.728 s. The uncapped run took 3.036 s. The three playback instances overlapped in separate stages.

| Visible checkpoint | Replay step | Engine location |
| --- | ---: | --- |
| Title shows Begin | 157 | 2000/1/1 |
| Abe enters the barrel corridor | 425 | 2016/15/1 |
| Abe reaches the Packaging screen with the low ledge | 601 | 2016/15/2 |
| Abe reaches the first door after the hoist | 862 | 2016/15/9 |

The Windows Debug executable was `bd61f225a33ed17d6b21aacbade0eaa49c4ad299734525d7dd39129942f62ffa`.
The [local score report](../runs/replay-86f8e942260b40298345957a6566a970/report.json)
hash is `7046b831394038bfb18411ca6e7857c926e5ff30b1a675bdb0ede0aba4049e31`,
and the recorded native input hash is `a9e90bf37abaa2023f8a93a9d5789b8af1581fb5a12fa14e8c6012cab9ceb364`.
The record stage retains the seven `ao-capture-<step>.bmp` frames. Frame 795 shows Abe above the hoist ledge and frame 905 shows Abe standing before the first door. These are fresh-start segment checks in vanilla.

```powershell
python -B harness/oddysee-gameplay/replay.py --executable '<relive.exe>' --game-data '<stock AO data>' --converted-from '<trusted converted AO stage>' --profile vanilla --keys harness/oddysee-gameplay/routes/ordinary-rupturefarms-entry-v1.json --expectations harness/oddysee-gameplay/routes/ordinary-rupturefarms-entry-v1-expectations.json
```

## First secret entry

The [barrel sequence](rescue-first-secret-attempt-v2.json) restarts from the title and stops Abe over the foreground barrel before pressing Down. An earlier local attempt stood too far right. The second alignment dropped Abe into RuptureFarms path 15, camera 15, at step 611. The retained [first-secret checks](rescue-first-secret-attempt-v2-expectations.json) verify the start and entry.

The baseline recording reached the secret and failed while serializing its timer. The fatal diagnostic identified runtime type 7193, `eTimerTrigger`. The original AO timer inherited the base object's type zero. The shared timer uses its own runtime type for QuikSave. [AO replay](../../../Source/AliveLibAO/GameAutoPlayer.cpp) now maps the timer to the original movie type on both write and comparison. The runtime and QuikSave retain the shared timer type.

The identical sequence on the candidate reached camera 15 at step 611 and completed at step 685. The rendered images at steps 625 and 660 show Abe descending into the saw room and landing on the upper ledge alive. A separate uncapped native playback reached the same entry and completed with the same state trace.

| Artifact | SHA-256 |
| --- | --- |
| Baseline executable with numeric diagnostic | `902ea74d38507b6d9e6ecfe7f2645019aabff344d93d8a784d6cf8fdf75c40f6` |
| Matched failing log | `f7e38dff0ca59e5c15755c0dbf3992fad90ab6f2f5da41dd56ed55012a312f57` |
| Candidate executable | `5a9e80aa5a2dc725badc3b767538e7115895e58448adb09fd1b4db45f3e9b63c` |
| Candidate native recording | `af39007c5349e5524aa7928bfd9b6aa0fa89f13a4bbd6dec4b3a1711cb6c7200` |
| [Local matched run report](../runs/h3-first-secret-replay/report.json) | `65785b97cf7b35a609bc003ed5fba2acd97a42e1e37b3a47b7c413cb310413f8` |

## All-mods prefix checks

On the same candidate `5a9e80aa`, the ordinary prefix completed four
checkpoints in capture and three overlapping playbacks at step 920. Normal
playback took 32.957 seconds and uncapped playback took 3.042 seconds. The
first-secret capture reached the expected room alive and completed at step
685. The reports include effective all-mods settings. [Ordinary repeat](../runs/replay-6901e9bd129a4eaca959598363ec3911/report.json)
· [Secret capture](../runs/replay-52a366ea4c21429a999cac595a756305/report.json)

## Remaining route coverage

The [mine-room extension](ordinary-rupturefarms-mines-v2.json) follows
the original opening through the two Packaging doors and onto the central
ledge over the mines. The [synthetic retry](synthetic-rupturefarms-mine-retry-v1.json)
retains an attempt that stepped off the ledge while lining up a running jump.
The mine killed Abe at step 2037. The checkpoint restored him alive in the
same camera at step 2190. The [vanilla](../runs/milestone-2-integrated-dd1f2e24/attempts/mine-retry-vanilla/1/report.json)
and [all-mods](../runs/milestone-2-integrated-dd1f2e24/attempts/mine-retry-all-mods/1/report.json)
captures passed on `dd1f2e24`.

The rescue branch stops on the first secret's upper ledge before rescuing a
Mudokon. Every route still needs the rest of its traversal and an ending.
The casualty route needs a native casualty target, the speed route needs
verified timed sections, and the imperfect route needs a timestamped
human-play segment with reproduced mistakes and recoveries. PlayStation
gameplay synchronization remains open.

## Ordinary RuptureFarms mine crossing

The [gate v3 route](ordinary-rupturefarms-gate-v3.json) extends the mine-room approach from a fresh game. It starts the run on the middle platform at step 1990 and presses Space at 2002. Frame 2015 shows Abe crossing the right-hand gap, and frame 2070 shows him alive on the following passage above a worker and lever. The last movement drops him from the upper walkway to the labeled lever in the electric gate room. Frame 2360 shows Abe alive by the lever while the gate is active. The recording ends before using the lever.

The capture and a separate uncapped native playback passed the [eight state checkpoints](ordinary-rupturefarms-gate-v3-expectations.json) and completed at step 2370 in vanilla. Abe reached RuptureFarms path 15, camera 4, at step 2033 and camera 5 at step 2215. The replay took 2.873 seconds and used zero model calls.

| Artifact | SHA-256 |
| --- | --- |
| Frozen H4 executable | `dd1f2e24dfe2cb5cd877dc7bcc0a9933d235647986f89624104bf8ce5d44a30a` |
| Native recording | `174aa81213a420d60378a2fc82fdcafb2ac535e340acdedf13cc385e3d2622f7` |
| [Local score and frame report](../runs/h3-rupturefarms-gate-v3-score/report.json) | `58cad7c0befe6922ec2dc7eccdbc41f58593a89b134025ef5a1c99c926a1c7ce` |

The ordinary route resumes at the electric gate.
