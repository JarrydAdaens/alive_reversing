---
name: milestone-2-controller-recording
description: Record and replay controller gameplay from normal Oddysee sessions.
---

# Implementation plan — Controller recording

[Milestone 2 H0](../../../milestones/milestone-2.md#h0-input-recording) owns
delivery status. The first delivery is for Oddysee. Exoddus is follow-up work.

## Controller capture and playback

1. Inspect the gameplay input path in `Source/relive_lib` and identify the
   controller actions before they merge with keyboard input. Reuse deterministic
   replay machinery from [H2](../native-replay/plan.md) where it preserves that
   boundary. The player recorder's format and entry points accept only controller
   gameplay actions. Exclude keyboard events, text, scancodes and actions mapped
   from the keyboard. Do not sample the combined input mask or accept legacy
   keyboard event streams through the player playback path.
2. Record controller presses, holds, releases and simultaneous actions against a
   monotonic gameplay simulation step. Preserve build, profile and start
   provenance. Replay injects controller gameplay actions at those steps and
   verifies outcomes without reading or synthesizing keyboard input. A run that
   depends on live keyboard gameplay may diverge and requires a successful replay
   before it can be used as a fixture.
3. Pause capture and its step counter when the pause menu opens. Resume on return
   to gameplay, sampling the controller at the first resumed step. Exclude the
   controls that open, navigate and close menus from the recording. Playback
   starts at a declared gameplay start and never drives menu navigation. Check
   whether elapsed pause time affects subsequent gameplay timing and account for
   it without recording menu inputs.

## Player controls and recording retention

Add a persistent `Input Recording` toggle to the Oddysee Mods screen. Default
to On when no preference has been saved. Preserve an explicit Off setting.
Both automated test profiles keep owner recording Off. In the pause menu show `REC` with a
flashing red dot and a `PAUSED` label when a recording session is suspended.
Drive the flash with a UI clock that advances during pause. Hide the indicator
when no recording session is active.

| Event | Recording outcome |
| --- | --- |
| Checkpoint or ending | Seal the chunk. Start a new chunk at the checkpoint if play continues. |
| Death | Seal the attempt with its death outcome. Link it to the next chunk at respawn for continuous replay. |
| Crash | Keep the recoverable input prefix in a separate crash bucket with available diagnostics and the last recoverable step. |
| Player load, QuikLoad or quit | An accepted transition discards only the active chunk. A recording after a player load has separate start provenance. Automatic respawn stays in sequence. |

Write the active stream incrementally. Journal accepted transitions as outcome
metadata so intentional exits can be distinguished from crashes. Retain an
unclassified interruption when the cause is unknown. Keep raw captures and
personal saves local. Pass verified chunks and their expectations to H3 for
review before repository inclusion.

## Acceptance checks

- On a rendered Oddysee build, verify a default game produces recordings.
  Turn the Mods setting Off and confirm that recording stays disabled through restart.
  With an active recording, pause, check the flashing red dot and paused label,
  move through the menu, and unpause. Verify the stream and gameplay counter do
  not advance while paused and capture resumes on the next gameplay step.
- Exercise controller presses, holds and releases across a pause. Use harmless
  synthetic keyboard events in the game and in another focused window, including
  a key bound to the same action as a recorded controller button. Verify that
  neither keyboard nor menu events or their mapped actions appear in the stream.
  Verify player playback rejects keyboard records and does not drive a menu.
- From New Game, reach a checkpoint, die, respawn and reach the next checkpoint.
  Replay the linked chunks continuously and replay an individual chunk from a
  validated start. Check ending retention separately if a short fixture is needed.
  Force a game-process failure in disposable staging and recover the prefix.
  Exercise each manual discard event and confirm already sealed chunks survive.

## Verification

The initial Windows Debug candidate built from `7f3db72e9` plus the H0 working tree.
Its executable SHA-256 is `b2c0c63aa3d224bd313f10bf5aa8a84611463556dde5a122ead15587a50b960a`.
CTest passed 153 enabled tests with two disabled. The profile verifier loaded
the staged named save in both profiles and read back recording disabled in each.
The existing Paramonia keyboard fixture also recorded and replayed successfully.
The staged Exoddus build opened its window and wrote a legacy recording.

On a rendered Oddysee build, a virtual Xbox controller started a new game,
paused and moved through the menu. The red dot flashed beside `REC PAUSED`.
The pending file had the same size and SHA-256 before and after pause navigation,
then resumed growing. The stream included Right plus Run and Right plus Hop.
A keyboard-only Run probe did not add its action. The candidate recorded its
first checkpoint and replayed it in 16 steps. Playback rejected a mutated record
containing a pause action before starting the game.

In the rendered candidate, F5 saved Abe's position, controller movement changed
the camera and F6 returned to the saved camera. The journal recorded the QuikLoad
and a subsequent quit to the menu. The sealed checkpoint survived. An abruptly
terminated disposable run retained complete input lines in its recovery directory
as an unclassified `.pending` file.

The default-On Windows Debug candidate (`c2d6456f7465e3adc496c1bfdcb3e4420a05d8b6f8adbbc9ce84286d34081170`)
recorded and replayed its first checkpoint in 16 steps with no recording setting in
the staged INI. The engine suite passed all 153 enabled tests. Both automated
profiles reported recording Off through named restore.

Remaining runtime checks cover the Mods toggle across restart, named-save
controller replay, continuous death and respawn replay through the next
checkpoint, ending retention and a classified engine crash. The
[controller recording guide](../../../../harness/oddysee-gameplay/README.md#controller-recordings)
describes the supported replay starts and retained local evidence.
