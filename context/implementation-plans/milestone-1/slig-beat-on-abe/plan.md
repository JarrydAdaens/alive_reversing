# Plan for Story 1.20 — Let a possessed Slig knock Abe down

[Milestone 1, Story 20](../../../milestones/milestone-1.md#story-20) owns
acceptance and delivery status. The player requested the Beat reaction and an
independent switch in Oddysee's Mod Options.

## Outcome and scope

With **Slig Beat on Abe** enabled, a possessed Slig can hit Abe with the
existing Beat move. The impact knocks Abe down, breaks his chant and puts
control back on Abe. The same living Slig switches to enemy AI with Abe
already spotted. The guard's normal sight and shooting rules determine
whether and when it fires. Switching the option off restores the original
interaction, where a Beat swing at Abe leaves possession intact. This is
an Oddysee-only option and applies independently of the Mudokon Slap and
Separate Chant Controls options.

## Current behavior and affected code

- The Beat swing checks for worker Mudokons on frame 8. The same motion
  serves the possessed Slig and the AI worker-beating behavior.
  [Slig Beat](../../../../Source/AliveLibAO/Slig.cpp#L3900) ·
  [Worker hit](../../../../Source/AliveLibAO/Mudokon.cpp#L812) ·
  [Abe knockback](../../../../Source/AliveLibAO/Abe.cpp#L1196)
- Abe's existing damage path hands control back on a fatal hit. The
  normal Slig possession paths also include timers and death behavior.
  The Beat handoff needs to stop Abe's chant and clear possession state
  while keeping the guard alive and ready for its existing spotted-enemy
  response. [Abe damage](../../../../Source/AliveLibAO/Abe.cpp#L3573) ·
  [Slig possession](../../../../Source/AliveLibAO/Slig.cpp#L774) ·
  [Enemy response](../../../../Source/AliveLibAO/Slig.cpp#L1418)
- The Mod Options page binds each row to an Oddysee INI preference. Test
  profile readback and controller recordings also describe effective gameplay
  settings. [Mod Options](../../../../Source/AliveLibAO/MainMenu.cpp#L127) ·
  [Preferences](../../../../Source/AliveLibAO/ModPreferences.cpp) ·
  [Profile verifier](../../../../harness/oddysee-gameplay/run.py) ·
  [Controller recording](../../../../Source/AliveLibAO/ControllerRecording.cpp#L170)

## Implementation order

1. **Establish a baseline.** Stage a room with a possessable Slig on Abe's
   floor and a stock worker in reach for comparison. Capture the worker's
   fall, time down and recovery. Verify the same swing passes Abe in the
   baseline and identify the normal AI response for that guard. Reuse
   [StagePlaytest.ps1](../../../../Scripts/StagePlaytest.ps1) and the
   [Oddysee gameplay verifier](../../../../harness/oddysee-gameplay/README.md).
2. **Add the option.** Extend the existing Oddysee preference, Mod Options
   row and harness profile readback. Default it on for new and older INIs
   that lack the key. Use on for `all-mods` and off for `vanilla`. Record the
   setting so replay can reproduce it. Keep earlier recordings on their
   original behavior when they lack the new setting, with the override
   confined to playback.
3. **Implement the impact and handoff.** Extend Oddysee's existing Beat hit
   check for a player-possessed Slig striking a live, chanting Abe in reach
   with the option on. Keep the stock impact frame, facing, collision and
   worker-hit behavior. Apply the hit once. Match the worker's fall and
   recovery with Abe's animations, stop the chant and its effects, and
   return control and the camera to Abe. A held chant must not restart
   possession during the handoff. Clear the Slig's possession timers and
   switch the same living guard to its normal response to a spotted Abe.
   Let that response handle aiming, delay and shooting.
4. **Verify the combined behavior.** Use the baseline room for the on/off
   comparison, the normal level geometry for the shooting outcome, and
   the existing save routes for possession and post-impact recovery.
   Record the outcomes and the tested revision here.

The preference work can proceed while the baseline room is prepared. The
main uncertainty is matching the worker reaction with Abe's own knockdown
motions and transferring control safely on the impact frame.

## Verification

- With the option on, confirm one landed Beat takes Abe from chanting to
  falling and back to player-controlled recovery. Check the same Slig is
  alive, alert and AI-controlled immediately after the hit. Verify the
  existing shooting response against exposed Abe and the normal outcome
  when the guard loses sight of him.
- Compare the same input from out of reach and with the option off. Verify
  that the swing leaves Abe and possession alone in both cases. Confirm
  the worker hit and ordinary manual depossession in the same build.
- Check the checkbox with keyboard and controller. Confirm the missing-key
  default, persisted off/on choices across relaunch and named load, both
  test profiles, and both Separate Chant Controls settings. Exercise old
  and new recording settings.
- QuikSave while possessing the Slig before the strike, then check the
  same hit after QuikLoad. Check any save accepted after the handoff
  restores the correct controlled character and cannot apply the strike
  again. Run the Windows Debug build, engine tests and `git diff --check`
  using [AGENTS.md](../../../../AGENTS.md#commands-and-constraints).

## Implementation and evidence

The option defaults to On. Beat uses the existing impact frame and worker
target priority. Abe uses his own knockback and get-up animations. The
blow leaves Abe's health intact. The same guard uses its normal alert and
shooting behavior after possession ends.

- Staged RuptureFarms path 15, camera 4 on Windows Debug. The pre-change
  executable and vanilla profile both swung through Abe. With the option
  on, a landed swing changed Abe from chant to knockback on the same
  impact frame as a worker hit. Abe got up and the same living guard
  warned him before shooting. A miss preserved possession. Holding the
  chant input through the hit and recovery did not resume possession.
- The stock worker fall, crouch, and return to work matched the baseline.
  Manual depossession still ran its normal sequence. In a shadow zone the
  guard entered its listening response on impact and later fired after
  Abe made noise.
- QuikLoad restored possession and allowed the hit again. A save during
  Abe's get-up restored the get-up and the guard's AI continued to its shot.
- A legacy controller fixture replayed with the current default On. The
  same fixture with the Beat bit set replayed with the local setting Off.
  An unrelated preference mismatch still failed validation.
- The Windows Debug build and all 160 engine tests passed. Preference
  tests round-tripped all 512 combinations and checked both effective
  profiles. The Oddysee profile adapter self-test passed.
- Live menu navigation and persistence remain unverified. The staged
  normal launch stayed on the loading screen after the opening sequence.
  Persistence was verified through the engine preference tests.
