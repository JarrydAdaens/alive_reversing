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
to Off, including for upgraded settings. The setting controls capture of normal
play. The harness stages recording preferences explicitly so routine test
profiles do not turn on owner recording. In the pause menu show `REC` with a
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

- On a rendered Oddysee build, enable the Mods setting and confirm it persists
  through restart. Verify the default and disabled states produce no recordings.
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
