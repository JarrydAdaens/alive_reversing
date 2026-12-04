# AO-PARAMONIA-002 — QuikLoad resets the armed timed mine

The stock Paramonia timed mine at level 2018, path 1, camera 3 is armed with
the same ordinary slap as [AO-PARAMONIA-001](AO-PARAMONIA-001.md). After
landing, Abe crouches and slaps the mine. F5 at replay step 92 saves world
frame 83. The [case input](../../scenarios/paramonia-armed-mine-load-keys.json)
adds F6 at step 115. The matched control omits the F6 press and release.

| Observation | Control | QuikLoad |
| --- | --- | --- |
| Before F6 | At step 103 both captures have the same rendered frame hash, `786fdc41c956d318996b6368a91561c5afce16a6682748e984308020f55ff78e`. | Same frame. |
| Saved position | The game runs past world frame 83. | The game restores world frame 83 at step 116. |
| Damage | Mine kills Abe at world frame 158, step 167. | Abe stays alive through step 350. The expected death at restored world frame 158 is missing. |

| Local report | SHA-256 |
| --- | --- |
| [Control](../../runs/replay-03d7a28ef3cc4287bc5c067d43d75666/report.json) | `95157649c75e0c2e5cd8477061ec921499a5624aff3328243fdca0c71b5567e5` |
| [QuikLoad](../../runs/replay-e476e0cad5da49eba1a628878e1e5834/report.json) | `e3f1223487b92922abc66aea0406e71fed399ac7cfab1ddb85d8cdd3e3a11010` |

Both reports identify the staged Windows Debug executable
`bd61f225a33ed17d6b21aacbade0eaa49c4ad299734525d7dd39129942f62ffa`.
The test starts from a disposable named fixture with all mods effective.

## Repair verification

Oddysee now saves an armed timed mine's placement, deadline, tick cadence and
animation phase. Restore checks the placement type and marks the restored
object as created after restoring the map flags. This prevents a second,
idle mine from spawning at the same placement. The moving-bomb record
keeps its existing layout and restore path.

The [regression expectations](../../scenarios/paramonia-armed-mine-load-expectations.json)
passed in the rendered capture, two 30 FPS playbacks and one uncapped playback.
All four rewound to world frame 83 at step 116, the blast killed Abe at world
frame 158 at step 192, and the death retry returned him alive to world frame 83
at step 342. All reached step 350. The capture at step 103 retained the same
hash as both before runs. The two normal playbacks took 13.799 and 14.202 seconds.
The uncapped playback took 2.855 seconds.

A second rendered capture added an F6 press and release at steps 142 and 144.
Both manual loads returned to world frame 83. The second load was detected at
step 143 and the mine killed Abe at world frame 158 at step 219. The capture
completed at step 350.

| Local report | SHA-256 |
| --- | --- |
| [Repaired capture and playbacks](../../runs/replay-0b63843f51cb449080286f3413f2b025/report.json) | `bc1a65ff5cbce7f75a542c847c96205b63c441a7c8d6d8c58466ae30e151d102` |
| [Repeated F6 capture](../../runs/replay-1808ca3e0b3645e48f5ef7202f49bbe3/report.json) | `8e2cb15c52a487f518d1f69b69a2a4c34e6f6b88af8d9be91df91733972a4ad9` |

The candidate executable hash was
`dd1f2e24dfe2cb5cd877dc7bcc0a9933d235647986f89624104bf8ce5d44a30a`.
The SDL3 DLL hash was
`9fa7bcb4c3667bfe4cf5e5b740a1da708151af0d499c2d0afee50c9874ba181c`.
The Windows Debug build and all 153 enabled engine tests passed.

The native recording also contains the nearby Slig at (2513, 798). The
[read-only object check](../../paramonia_mine_objects.py) found one mine
and a healthy Slig at world frame 156 after the F6 rewind. Frame 157 contained
the blast and no mine. The Slig's health was zero at frame 158. By frame 201
the blast and Slig had both been removed. The checked recording SHA-256 was
`33488452c0c422a5f2f65cae419b4c8797070c3cc393a7c1c06d7341ad1c94c6`.

```powershell
python -B harness/oddysee-gameplay/paramonia_mine_objects.py '<passed armed-mine replay report.json>'
```

The same build also restored the existing moving-bomb record in Scrabania
2022/3/1. The smoke fixture placed Abe at (316, 323) on the stock floor and
used F5 at step 64 and F6 at step 109. Three moving bombs were visible before
and after the load. Abe was alive at the restored frame 55 and the capture
reached step 155. [Scrabania smoke report](../../runs/replay-55ac520d73ae4cfc8ad821c9a74bc270/report.json)
SHA-256 `4037a1d426b744500b5f0a4b4874c7d47d94b31e4504b9cef6943cb7cea234d3`.

## Manual slot replacement

On executable `cdd385a2`, a second F5 at step 103 replaced the slot saved
at step 92. F6 restored world frame 94 at step 116. The single-F5 control
restored frame 83. The armed mine killed Abe at the original world frame
158, now at step 181, and the death retry restored him alive to the
second snapshot at step 331. The capture, two normal-speed playbacks and
one uncapped playback all passed through step 350.
[Overwrite inputs](../../scenarios/paramonia-manual-slot-overwrite-keys.json)
· [Expectations](../../scenarios/paramonia-manual-slot-overwrite-expectations.json)
· [Score report](../../runs/replay-ec84140216334f3ba8924d194c3c09d1/report.json)

To repeat the scored capture, first make the disposable named start with
`timed_mine.py make-fixture` as documented in the [harness README](../../README.md#native-paramonia-replay).
Run the native verifier with a stock AO stage and the timed-mine expectations.

```powershell
python -B harness/oddysee-gameplay/replay.py --executable '<relive.exe>' --game-data '<stock AO data>' --converted-from '<trusted converted AO stage>' --profile all-mods --fixture '<disposable Paramonia save.json>' --keys harness/oddysee-gameplay/scenarios/paramonia-armed-mine-load-keys.json --expectations harness/oddysee-gameplay/scenarios/paramonia-armed-mine-load-expectations.json
```
