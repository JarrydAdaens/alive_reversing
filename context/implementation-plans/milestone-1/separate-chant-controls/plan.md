# Implementation plan — Separate Possession and Spirit Chants

[Milestone 1, Story 18](../../../milestones/milestone-1.md#story-18) owns the
requirements and delivery status.

## Outcome

In Oddysee, let Abe possess a Slig, open a bird portal or use a chime lock
without spending a held power. Add **Separate Chant Controls** under Mod
Options, off by default. Keep classic Oddysee and Exoddus controls intact.
Preserve ring lifetime, target selection, saves, checkpoints and existing
GameSpeak bindings. No new save format, controller configuration screen or
changes to Exoddus gameplay are needed.

## Where the decision belongs

The [shared input mapper](../../../../Source/AliveLibAE/Input.cpp#L891)
still has the SDL shoulder positions. It currently counts mapped commands
and reduces the combination to one `eChant` bit. By the time
[Oddysee reads it](../../../../Source/AliveLibAO/Input.cpp#L457), the pair
is lost. Preserve the pair's meaning in the mapped input. Let Abe decide
whether to use a power **once, when a chant starts**.

| Input with the option enabled | Mapped intent | Result at chant entry |
| --- | --- | --- |
| LT + RT or L2 + R2 | Possession | Ordinary chant with any held power preserved |
| LB + RB or L1 + R1, or the bound keyboard Chant key | Spirit | Emit red once, transform with blue once, or begin ordinary chanting immediately if empty |
| Mixed pair, three or four shoulders, single shoulder or none | No gamepad chant | Leave other mapped actions available |

## Implementation order

### 1. Add the preference and make room for it

This can proceed alongside fixture preparation. Reuse Stories 7 and 14.

- Add `mSeparateChantControls = false` to [ModPreferences.hpp](../../../../Source/AliveLibAO/ModPreferences.hpp)
  and `separate_chant_controls` to [kPreferences](../../../../Source/AliveLibAO/ModPreferences.cpp).
  This covers INI read/write and both profile overrides. Keep Input Recording
  disabled in both test profiles. [ResourceManagerWrapper](../../../../Source/relive_lib/ResourceManagerWrapper.cpp)
  already reports the effective keys and applies changes after a successful write.
- Append the seventh row in [MainMenu.cpp](../../../../Source/AliveLibAO/MainMenu.cpp#L127).
  Size the option table and [box and tick arrays](../../../../Source/AliveLibAO/MainMenu.hpp#L315)
  from one count. At the current spacing the seventh box starts at y=199
  and overlaps the save error at y=203. Reduce row spacing and adjust the
  focus rectangle. Inspect all seven rows with the last selected, checked
  and unchecked, including the error message. Check keyboard and pad wraparound.
- Extend [ModPreferencesTests](../../../../Source/relive_lib/tests/ModPreferencesTests.cpp)
  for missing and old settings, both values after restart, failed writes
  and opposite on-disk settings under each profile. Require the new key in
  [run.py](../../../../harness/oddysee-gameplay/run.py) and exercise missing
  and wrong values in its self-test. Check startup and named restore.

### 2. Preserve chant intent through input and replay

Use the effective setting from step 1. This is the main shared-code risk.

- Supply an AO-only mode to the shared mapper from the
  [engine loop](../../../../Source/relive_lib/Engine.cpp#L477) before sampling.
  Keep it off for AE and stock demos. When off, retain both existing
  compile-time mapping branches and all original power handling.
- In `MapPadActions`, inside the existing direction guard, compare only
  [SDL slots 4–7](../../../../Source/AliveLibAE/Input.cpp#L252) against the
  two exact masks. Keep trigger thresholds, single-button bindings, movement
  and speech handling. Apply the same rule to the mixed and controller-only
  samples, without leaking keyboard input into controller recordings.
- Keep `eChant` for both so Slig, chime lock and other chant consumers
  continue to work. Propose one AO Possession qualifier in unused bit 25 of
  the [shared 32-bit actions](../../../../Source/AliveLibAE/Input.hpp#L69).
  Bare `eChant` remains power-capable, including keyboard and older mapped
  input. Read the qualifier from the same shared pad as `Input_IsChanting`
  in [AO input](../../../../Source/AliveLibAO/Input.cpp). Avoid truncation in
  the 16-bit AO pad and avoid polling physical buttons during playback.
- In [ControllerRecording.cpp](../../../../Source/AliveLibAO/ControllerRecording.cpp#L26)
  carry the qualifier through capture, resume and playback. Assign the
  preference its own free bit (8). Preserve legacy slap compatibility and
  treat absent preference bits as classic. Reject a qualifier without chant
  or with the option off. Test both intents on replay, mismatched settings,
  malformed frames and a pre-change recording with the option off.

### 3. Choose the power once and continue ordinary chanting

Use step 2's intent. Keep the new decision local to AO
[Abe.cpp](../../../../Source/AliveLibAO/Abe.cpp) and [Abe.hpp](../../../../Source/AliveLibAO/Abe.hpp).

1. Route enabled chant starts from both [idle](../../../../Source/AliveLibAO/Abe.cpp#L3606)
   and [DoGameSpeak](../../../../Source/AliveLibAO/Abe.cpp#L1359) through the
   same decision. Preserve control-return blocking via `mBlockChanting`.
   Reuse ordinary motion 150 initialization, including chant state, timer
   and sound. Keep classic entry differences when disabled.
2. Latch the decision at entry. Only a Spirit start holding a red ring may
   emit it at the existing [motion 150 emission point](../../../../Source/AliveLibAO/Abe.cpp#L9041).
   Consume that permission once, then continue the normal chant. A later
   button change or newly awarded power cannot arm it. Preserve speaking and
   Ohm events, possession, portal handling and normal expiry.
3. Only a Spirit start with an active blue charge enters motion 162. Leave
   [Shrykull's target result](../../../../Source/AliveLibAO/Shrykull.cpp#L262)
   and `ExitShrykull` in charge of retaining or consuming the power. At
   [motion 163 completion](../../../../Source/AliveLibAO/Abe.cpp#L9525),
   enter ordinary chanting directly if still held. With input released,
   keep the normal finish. Never run power selection again for that hold.
4. Keep hold state transient and separate from save data. Clear pending
   emission on interruption. On restoration into an active chant, resume
   ordinary chanting without issuing a fresh power request. Check release,
   pause/resume, loss of control, death and load for stale state. Keep
   current save eligibility, including the existing Shrykull exclusions.

## Verification and recovery

Add focused cases to [relive_lib_tests](../../../../Source/relive_lib/CMakeLists.txt#L861)
for all 16 shoulder masks, direction and keyboard combinations, classic and AE
mapping, and sequences across frames. Cover both start paths, tap versus
hold, direct pair changes, overlap, a new power during a hold, and release
then re-press after a no-target transformation. Exercise production decisions
in these tests. Use staged gameplay for animation, lifetime and interaction evidence.

Follow [Windows build and SDL3 setup](../../../../AGENTS.md#commands-and-constraints).

```powershell
cmake --build build --config Debug --target relive relive_lib_tests
ctest --test-dir build -C Debug -R '^relive_lib_tests$' --output-on-failure
python harness/oddysee-gameplay/run.py --self-test
git diff --check
```

Run the [two-profile verifier](../../../../harness/oddysee-gameplay/README.md#contract)
with stock AO data, a disposable named save and a known destination camera.
Verify `vanilla` off and `all-mods` on at launch and after restore. Use
separate ordinary [staged builds](../../../../AGENTS.md#commands-and-constraints)
via `./Scripts/StagePlaytest.ps1 -Game AO` and `-Game AE` for physical
controller checks. Strict keyboard replay cannot establish SDL chord behavior.

| Staged case | Required observation |
| --- | --- |
| AO red, blue with target, and empty | Try both pairs from each start. Complete an ordinary interaction on triggers, confirm power remains within its lifetime, then spend it on bumpers. Verify Slig possession and return, a portal and a chime lock across the runs. Both pairs work empty. |
| AO blue without target | Hold through return. Observe one transformation, retained charge and ordinary chant. Release and press again to retry. Repeat with release during transformation and verify normal finish. |
| AO transitions | Check red and blue held handoffs, keyboard Chant, staggered presses, mixed pairs, three and four shoulders, and triggers through overlap to bumpers. No accidental spend or repeated activation. |
| AO settings and saves | Toggle off in the menu and verify a classic mixed pair and original red and blue behavior. Relaunch and load a save made under the opposite setting. Check QuikSave, QuikLoad during a supported chant, named restore and checkpoint recovery. |
| AE | Compare chanting, mixed shoulders, GameSpeak and quick save/load with the pre-change build. |

Keep fixture data, saves and recordings local. Record build identity, fixture
conditions, observed power before and after, and any unavailable cases here
during implementation. A missing fixture leaves that check open. If a
regression appears, compare the same sequence with the option off and the
baseline build. Isolate mapping, replay or motion changes before continuing.

## Input overlap

Switching directly from triggers to bumpers or passing through an invalid
shoulder combination cannot spend a power. The mapper tracks overlap separately
for live and controller-only samples. Triggers take priority when the keyboard
Chant key is held at the same time. A new Spirit start is available after
release.

## Implementation evidence

- The normal Windows Debug build, CTest, and profile verifier self-test passed.
  Engine tests cover all 16 shoulder masks, direction suppression, overlap,
  keyboard priority, settings persistence and failed writes, and playback
  acceptance of both intents, older classic recordings, and malformed input.
- The rendered two-profile verifier checked `vanilla` off and `all-mods` on
  at startup and after the same named restore to RuptureFarms path 20, camera 6.
  Run `7483a5bc84bb4f19bb3ae4901ef98604` contains the machine-local report for
  the final normal executable.
- A disposable Windows observer drove a virtual Xbox-style controller through the
  SDL input path. In RuptureFarms path 15, camera 4, triggers possessed the
  stock Slig and returned control to Abe with each power intact. The fixture
  held the Slig in place until possession. A separate blue-charge start in the
  same room hit a target, spent the charge, and continued chanting. In camera 1,
  blue without a target retained its charge and transformed once per hold,
  including from the GameSpeak transition. Releasing during transformation used
  the original finish, and a fresh press could transform again.
- In RuptureFarms path 15, camera 8, triggers opened the bird portal while keeping
  the ring. A staged Scrabania Temple path 3, camera 5 start acquired control of
  the chime lock and kept its ring. Empty-power starts, classic mixed shoulders,
  keyboard Spirit Chant, and a red-ring QuikSave during Possession Chant also
  passed. QuikLoad restored the ring while bumpers were held and allowed the next
  fresh Spirit Chant to spend it.
- Keyboard and virtual-controller navigation wrapped to the seventh option and
  toggled it across restarts. Captures confirmed the selected row fits the panel.
  A staged Exoddus session accepted the classic mixed shoulder input.

The disposable fixtures, input traces, and menu captures are local under
`build/playtests/story18-probe-bin`. Physical-controller coverage, the menu
save-error display, checkpoint/death recovery with a held chant, and a full
Exoddus gameplay pass covering GameSpeak and QuikSave/QuikLoad remain open.
