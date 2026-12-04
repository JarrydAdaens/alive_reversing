# Stockyard Escape rock-sack replay

This fixture starts Abe alive at (3451, 788) in Stockyard Escape 2020/3/3
with an empty throwable inventory. It uses the stock one-rock sack. The
script walks Abe under the sack, crouches and picks up the rock, then aims
right, throws and attempts a second throw after the inventory is empty.
[Keyboard input](../../scenarios/stockyard-rock-pickup-throw.json)
· [Start expectations](../../scenarios/stockyard-rock-expectations.json)

On executable `dd1f2e24`, native capture entered the expected camera and
stopped in the legacy object serializer on runtime type 7197,
`eThrowableArray`. Before the AO and AE throwable implementations were
shared, AO's array inherited object type zero. The AO recorder now maps the
shared object's type to that original value when writing and comparing native
recordings. The same start and inputs passed capture on `cdd385a2`.
[Baseline report](../../runs/replay-3a41396577f84e15822c9420140ea11f/report.json)
· [Matched capture](../../runs/replay-73d1980713be4f4282aec0f9650f183c/report.json)

The longer all-mods script completed one capture and two 30 FPS playbacks
plus one uncapped playback. The scorer observed one spawned rock at frame
3, Abe's pickup at frame 77 and removal of the ground rock by frame 83.
The thrown rock moved from (3529, 778) at frame 161 to (3624, 796) at frame
171, and was gone by frame 183. The second attempt produced Abe's empty
throw response at frame 211 without creating another projectile.
[Long capture](../../runs/replay-12f484bca3ca4f638489ed68a94bc1b9/report.json)
· [Playback report](../../runs/replay-139d2baac7a94846af4d9d46a44abc21/report.json)

The same object samples passed in independent vanilla and all-mods
campaign captures on executable `cdd385a2`, including the second attempt
with an empty inventory.
[Vanilla score](../../runs/milestone-2-recorder-follow-up-cdd385a2/attempts/stockyard-rocks-vanilla/1/object-score.json)
· [All-mods score](../../runs/milestone-2-recorder-follow-up-cdd385a2/attempts/stockyard-rocks-all-mods/1/object-score.json)

Make the disposable start from the retained Elum-on-foot JSON template. Run
the native verifier with the intended profile and then score its report.

```powershell
python -B harness/oddysee-gameplay/stockyard_rocks.py fixture '<story1-elum-foot.json>' '<new Stockyard fixture.json>'
python -B harness/oddysee-gameplay/replay.py --executable '<relive.exe>' --game-data '<stock AO data>' --converted-from '<trusted converted AO stage>' --profile all-mods --fixture '<Stockyard fixture.json>' --keys harness/oddysee-gameplay/scenarios/stockyard-rock-pickup-throw.json --expectations harness/oddysee-gameplay/scenarios/stockyard-rock-expectations.json
python -B harness/oddysee-gameplay/stockyard_rocks.py verify '<capture report.json>'
```
