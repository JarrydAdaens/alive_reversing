# Implementation plan — Let Abe kill bats with rocks and grenades

[Milestone 1, Story 19](../../../milestones/milestone-1.md#story-19) owns the
requirements and delivery status. This plan covers Oddysee only. Reuse the
preferences from [Story 7](../../../milestones/milestone-1.md#story-7) and
the menu from [Story 14](../../../milestones/milestone-1.md#story-14).

## Approach

Keep the bat responsible for ending its attack exactly once. Let the existing
projectile callbacks decide when a throw connects and the existing explosion
code decide which area takes damage. **Bats Can Be Killed** defaults on.
Turning it off must also remove the new bounce, so check eligibility before
changing projectile motion.

[AO::Bat](../../../../Source/AliveLibAO/Bat.hpp) inherits from
`BaseAnimatedWithPhysicsGameObject`. The [throwable scan](../../../../Source/relive_lib/GameObjects/BaseAliveGameObject.cpp#L63)
can already see it, but both explosion loops visit only `gBaseAliveGameObjects`.
Keep the hierarchy and lists intact. Making bats alive actors would also put
them in their [own target search](../../../../Source/AliveLibAO/Bat.cpp#L222).
Avoid setting `CanExplode` on bats because [meat](../../../../Source/AliveLibAO/Meat.cpp#L315)
also bounces off those objects.

## Implementation order

### 1. Establish the reference and playable starts

These checks can proceed independently of the menu work. Fixture setup is
the largest uncertainty. Use [fresh AO stages](../../../../AGENTS.md#commands-and-constraints)
and capture the unmodified build's behavior before changing collision handling.

- Step through the [Stockyards footage](https://www.youtube.com/watch?v=BXSZEb2WYAY)
  from just before contact until the bat disappears. Record the timestamp,
  motion and visible effect here. The fall versus burst decision stays open
  until the frames establish it. If the footage is inconclusive, continue
  the mechanics and leave visual acceptance open for a clearer clip.
- A read-only scan of an existing local conversion found three bat placements
  and a rock sack in Stockyards path 2, camera 3, and three bats and a mine in
  path 3, camera 2. Confirm active bats, scales and a repeatable crossing in
  fresh stock data. These are candidates, with no live encounter verified yet.
- [Both paths use overlay 6](../../../../Source/AliveLibAO/PathData.cpp#L216).
  [Abe's throw factory](../../../../Source/relive_lib/GameObjects/BaseThrowable.cpp#L54)
  selects rocks there even if the inventory count changes. For a grenade
  test, start on a grenade overlay and arrange a live bat with a valid flight
  line in a disposable fixture if no stock encounter exists. Exercise Abe's
  normal throw and record any fixture adjustments separately from stock runs.
  Keep the shipped maps, overlay table and inventory rules unchanged.

### 2. Wire the option through settings, menu and profiles

This is a small extension to existing preferences. The layout also needs
to accommodate [Story 18](../separate-chant-controls/plan.md) if it lands first.

- Add `mBatsCanBeKilled = true` to [ModPreferences.hpp](../../../../Source/AliveLibAO/ModPreferences.hpp)
  and `bats_can_be_killed` to [kPreferences](../../../../Source/AliveLibAO/ModPreferences.cpp#L14).
  This supplies INI round trips and the `all-mods` on / `vanilla` off overrides.
  Read the effective preference at contact. Keep it independent of gameplay saves.
- Add **Bats Can Be Killed** to [kModOptions](../../../../Source/AliveLibAO/MainMenu.cpp#L127).
  Use one row count for the table and [box and tick arrays](../../../../Source/AliveLibAO/MainMenu.hpp#L315).
  At [current spacing](../../../../Source/AliveLibAO/MainMenu.cpp#L2154) row seven
  starts at y=199 and overlaps the error at y=203. Adjust spacing and focus
  bounds for the actual count. Verify the last row on and off, the error
  message, keyboard and controller wraparound, and adjacent settings.
- Extend [ModPreferencesTests](../../../../Source/relive_lib/tests/ModPreferencesTests.cpp)
  including the comparison helper and six-bit combination loop. Cover fresh,
  old and invalid settings, failed writes, relaunch and opposite INI values
  under both profiles. Add the key to [REQUIRED_MODS](../../../../harness/oddysee-gameplay/run.py#L16)
  and test rejection of missing and incorrect values.
- Include the setting in [controller recording preferences](../../../../Source/AliveLibAO/ControllerRecording.cpp#L169)
  using a free bit. Treat older recordings without that bit as classic bat
  behavior. Check playback with the option off and rejection on mismatch.
  Preserve existing legacy slap comparisons and coordinate bit use with Story 18.

### 3. End the bat's attack and handle direct hits

After step 2, give [Bat.cpp](../../../../Source/AliveLibAO/Bat.cpp) one guarded
death operation shared by impacts and blasts. The main risk is a second hit
or another bat recruiting the victim before the engine removes it.

1. Reject disabled or already dead bats. Mark the bat dead immediately, release
   its target's chase count once if present and clear `mAttackTarget`. Share
   cleanup with the [destructor](../../../../Source/AliveLibAO/Bat.cpp#L80)
   and timeout as appropriate. Skip dead bats in [group recruitment](../../../../Source/AliveLibAO/Bat.cpp#L242).
   Keep normal screen changes, TLV reset and the existing mid-attack restore
   fallback. Assume clearing the current crossing follows normal respawn rules.
2. After step 1 resolves the reaction, play it once at the bat's position and
   scale. Use a short-lived visual effect for any fall or burst so the bat
   cannot bite, attract hits or repeat its death. Check [existing particles](../../../../Source/relive_lib/GameObjects/Particle.hpp)
   and [bat resource loading](../../../../Source/relive_lib/Factory.cpp#L894).
3. Allow eligible AO bats alongside the current targets in
   [Rock::OnCollision](../../../../Source/AliveLibAO/Rock.cpp#L344) and
   [Grenade::OnCollision_BounceOff](../../../../Source/relive_lib/GameObjects/Grenade.cpp#L471).
   Propose matching sprite scale for both, since AO's common scan ignores
   scale. Use the [animated object parameter](../../../../Source/relive_lib/GameObjects/Grenade.hpp)
   through the bounce callback to avoid casting a bat to `BaseAliveGameObject`.
   Guard shared code by game and type. Reuse the existing bounce response,
   stop the scan on contact and route `VOnThrowableHit` to the bat operation.
   Preserve fuse timing, pickup behavior and the separate instant-explosion path.

### 4. Include bats in both explosion paths

Once the death operation exists this work can proceed independently of the
bounce callbacks. For enabled AO only, scan `gBaseGameObjects` for live bats
at each existing damage pass. Reuse each caller's final camera-adjusted bounds
and scale test. Keep normal actor damage and sleeping Slig handling intact.

| Damage pass | Apply the existing rule to each bat |
| --- | --- |
| [AirExplosion::DealBlastDamage](../../../../Source/relive_lib/GameObjects/AirExplosion.cpp#L185) | Test bounding rectangle overlap with `expandedRect` and sprite scale equal to `mExplosionScale`. |
| [GroundExplosion::DealDamageRect](../../../../Source/relive_lib/GameObjects/GroundExplosion.cpp#L180) | Test the bat's position against inclusive left, right, top and bottom bounds and use the existing 2.75 scale comparison. |

[Grenade::BlowUp](../../../../Source/relive_lib/GameObjects/Grenade.cpp#L521)
creates an air explosion even after landing. Trigger a [mine](../../../../Source/relive_lib/GameObjects/Mine.cpp#L170)
or UXB separately to exercise the ground code. Repeated damage frames must
produce one reaction per bat, including when several are in range.

## Verification and recovery

Add focused tests to [relive_lib_tests](../../../../Source/relive_lib/CMakeLists.txt#L861)
using production eligibility, bounds and cleanup logic. Include both scales,
opposite layers, exact edges, a later expanding damage frame, duplicate hits,
dead-bat recruitment and multiple attackers. Follow the [Windows build and SDL3 setup](../../../../AGENTS.md#commands-and-constraints).

```powershell
cmake --build build --config Debug --target relive relive_lib_tests
ctest --test-dir build -C Debug -R '^relive_lib_tests$' --output-on-failure
python harness/oddysee-gameplay/run.py --self-test
git diff --check
```

Run the [two-profile verifier](../../../../harness/oddysee-gameplay/README.md#contract)
with a disposable named save and independently known camera. Check startup
and named restore. Use ordinary stages for menu writes and manual QuikSave.
Repeat each impact and blast case with the option off against the baseline.

| Staged case | Evidence to capture |
| --- | --- |
| Direct rock and timed grenade | Show contact, bounce, inventory change and immediate end of pursuit. Compare grenade detonation time with a control throw. Check that meat passes through bats and existing targets still react. |
| Near miss and range | Show no contact before a timed blast kills the bat. Test airborne and landed grenades and an actual ground explosion. Keep one bat outside every damage frame. Show Abe can still be hurt. |
| Crossing | Replay a route where the live bat bites Abe. Clear the hazard and finish the crossing without that bite. Compare the captured reaction with the reference frames. With the option off, confirm original flight and attacks and no bat-induced bounce or death. |
| Persistence | Toggle both ways and relaunch. Load a save made under the opposite setting. Exercise QuikSave and QuikLoad before and after contact, named restore, checkpoint recovery and camera re-entry. Check for repeated effects, stuck pursuit and changed respawn behavior. |
| Shared engine | Stage Exoddus with `./Scripts/StagePlaytest.ps1 -Game AE`. Compare grenade bounce, both explosion paths and quick save/load with the baseline. |

If a check fails, repeat from the same start with the option off and the
pre-change executable. Isolate the failing callback or damage pass before
changing shared behavior. Keep assets, saves and footage outside Git.

## Implementation evidence

- The preference occupies recording bit 9. A recording without that bit
  matches classic bat behavior when the option is off. Preference and
  playback tests cover the default, old and invalid INI values, profile
  overrides, round trips, failed writes and mismatched recording settings.
- The staged Stockyards path 3, camera 2 fixture loaded three full-scale bats
  on valid tracks from stock data. For the direct-rock test and matched
  pursuit runs, the path 2, camera 3 fixture removed the Slig and security orb
  and aligned one bat with Abe's throw. The normal throw consumed one rock.
  The rock reversed on contact, the bat's chase reference was released, and
  Abe crossed the tested section unharmed. In the same arranged pursuit with
  the option off, the rock passed through and the bat bit Abe.
- The grenade cases staged Stockyards bat placements on valid track lines in
  RuptureFarms path 15, camera 1, where Abe's normal throw yields a grenade.
  The direct hit reversed the grenade and reduced Abe's chase count from
  three to two. The fuse expired on the same step as the control. Separate
  near misses detonated in the air and on the floor, killed the matching
  full-scale bat on a later damage pass, and injured Abe. The distant and
  half-scale bats survived. The same blasts left all bats alive with the
  option off.
- A Stockyards path 3 mine killed one full-scale bat on the inclusive
  initial blast edge and another on an expanding damage frame. The third,
  half-scale bat survived, as did all three with the option disabled.
  A half-scale bat also survived a full-scale rock impact without causing
  a bounce. A normal meat throw passed through the staged bat in
  Paramonian Temple path 2, camera 12.
- A pre-hit QuikLoad restored all three staged bats and chase references.
  A post-hit save left two chase references. Reloading the camera recreated
  the absent placement through the existing TLV reset, without recreating
  its chase or replaying its death effect.
- Keyboard and SDL virtual gamepad checks wrapped through the eighth row
  and toggled the preference across restarts. Captures covered checked,
  unchecked, and failed-write states with Separate Chant Controls beside it.
  Both automated profiles passed startup and named restore on the final
  normal executable in run `89b958b64fc34a4eb4429718aa4369d8`.
- The normal Windows Debug build, all 160 engine tests, the profile adapter
  self-test, and the whitespace check passed.

The staged observer and traces are local under `build/playtests/story19`.
The linked YouTube guide was available as listing metadata, but playable
frames could not be retrieved. The current reaction is a short smoke effect
using existing Oddysee resources. The reference fall-versus-burst comparison,
an unmodified stock bite crossing, checkpoint death recovery, camera
re-entry by movement, and the full Exoddus gameplay comparison remain open.
