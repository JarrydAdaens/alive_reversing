---
name: milestone-1
description: Deliver Oddysee save and load improvements, GameSpeak hints, a rescue tracker, and Sacred Stone checkpoints.
metadata:
  version: "3.0"
  agentic_rails_source_version: "3.0"
  owner: "Jarryd Adaens"
  repo: "alive_reversing"
---
<!-- Adapted from the Agentic Rails context starter for R.E.L.I.V.E. -->

# Milestone 1 — Oddysee quick save and quick load

Let the player retry a section from a point they chose during play. This milestone
also tracks reported Oddysee save and respawn failures and verifies Exoddus save
and load behavior where it serves as the reference for Oddysee. It also adds
an in-game hint for both Oddysee GameSpeak modifiers. The new mod stories add a
pause-menu Mudokon rescue tracker, physical Sacred Stone checkpoints and
Mod Options for both features and the existing hints.

[Mod design](../design.md#oddysee-mods) · [Source intake](../dictations-tier-0/2026-11-29_oddysee-mod-design-stories.md)

## Story Index

| # | Story | Type | Status |
| --- | --- | --- | --- |
| 1 | [Quick save and quick load in Oddysee](#story-1) | Feature | In progress |
| 2 | [Keep the Paramonian Temple route playable after loading](#story-2) | Bug | Done |
| 3 | [Restore Elum after a cross-path checkpoint death](#story-3) | Bug | Done |
| 4 | [Verify Exoddus save and load edge cases](#story-4) | Investigation | Partially verified |
| 5 | [Show GameSpeak button hints while a speech modifier is held](#story-5) | Feature | Done |
| 6 | [Show Slig GameSpeak hints during possession](#story-6) | Feature | Done |
1Done2
1Done2
1Done2
1Done2
1Done2
1Done2
1Done2
1Done2

- [Story 15 - Enable or disable controller rumble](#story-15)
- [Story 16 — Let Abe slap Mudokons in Oddysee](#story-16) · Verified
- [Story 17 — Sort named saves on the Oddysee Load screen](#story-17) · Verified
- [Story 18 — Give Abe separate Possession and Spirit Chants](#story-18) · Implemented
- [Story 19 — Let Abe kill bats with rocks and grenades](#story-19) · Implemented
- [Story 20 — Let a possessed Slig knock Abe down](#story-20) · Implemented

## Stories

<a id="story-1"></a>

### Story 1 — Quick save and quick load in Oddysee

As a player of the original Steam release of Abe’s Oddysee, I want
Exoddus-style QuikSave and QuikLoad so I can retry a section from the state I
saved, including after Abe dies.

An upstream player requested the same feature to improve Oddysee’s playability.
[AliveTeam feature request #1689](https://github.com/AliveTeam/alive_reversing/issues/1689)

[Implementation plan](../implementation-plans/milestone-1/oddysee-quiksave/plan.md)
contains the source reference, reuse findings, restore design, verification matrix,
and upstream contribution notes.

#### Reuse findings

- AliveTeam’s `beta` at `155ae1d2637f21ae4762b012f6585acb4b962a41` already
  handles F5/F6 in Oddysee. It snapshots Abe, world state, switches, map-entry
  flags, and supported live objects. Upstream Windows x64 CI passed. The local
  playtest verified F5/F6, slot overwrite, and restoration from the adjacent room.
  [Source](https://github.com/AliveTeam/alive_reversing/blob/155ae1d2637f21ae4762b012f6585acb4b962a41/Source/AliveLibAO/QuikSave.cpp#L79-L138) · [Playtest record](../implementation-plans/milestone-1/oddysee-quiksave/plan.md#evidence-and-execution-record)
- Three agents checked 417 public branch heads across 52 accessible forks and
  descendants on 2026-11-26. Two additional listings returned 404. Sean Horton’s
  `audio` branch inherits the beta implementation. MrSapps’s related branches
  include an automation variant. [Sean Horton’s branch](https://github.com/sean-horton/alive_reversing/tree/0a67b300a43c6a0f05a35c0fc53653e0f60223b0) · [MrSapps’s automation branch](https://github.com/MrSapps/alive_reversing/tree/4da137865efc30af780fb42e1de8d38a2543a8b6)
- The upstream beta restores a separate checkpoint on death, has no dedicated pause-menu
  QuikSave or QuikLoad actions, and writes named saves as JSON. Continue the staged
  playtest on the beta-based fork to check which gaps remain.
  [Beta evaluation steps](../implementation-plans/milestone-1/oddysee-quiksave/plan.md#0-evaluate-the-existing-beta)

The fork's pause menu now offers QuikSave and QuikLoad. The Windows playtest
verified both directions of interoperability with F5/F6 and the empty-slot
state. [Playtest record](../implementation-plans/milestone-1/oddysee-quiksave/plan.md#evidence-and-execution-record)

#### Acceptance

- F5 and the pause menu capture one live session snapshot. F6 and the menu
  restore that same snapshot. A newer QuikSave replaces it.
- Save mid-jump, change the room, then QuikLoad and repeat by dying. Abe resumes
  the saved motion with gameplay objects, switches, and progress restored.
- A later automatic checkpoint replaces the active snapshot as in Exoddus.
  Restart Path recovers from a QuikSave in a trapped state.
- Existing Oddysee named saves remain compatible with the original executable
  and the mod. Use the original checkpoint path when no usable live snapshot
  is available. Verify Exoddus QuikSave and QuikLoad if shared code changes.
- Verify the Windows build with the original Steam data and launch it through a
  separate executable.

<a id="story-2"></a>

### Story 2 — Keep the Paramonian Temple route playable after loading

On Windows, a player loaded a named save after entering the first door on the
right in the Paramonian Temple. The Paramite failed to trigger the mechanism by
the wheel and wooden structure, leaving Abe stuck. The same save worked in the
original executable according to the reporter. Use the report's log and screenshot
to recreate a staged save on the playable beta-based fork. [Upstream report #1691](https://github.com/AliveTeam/alive_reversing/issues/1691)

#### Acceptance

- Record the level, path, camera, save route, and state of the Paramite and wheel
  before saving. Compare the restored state with the equivalent original-game
  save where practical.
- After loading a save from before the trigger, the Paramite can activate the
  mechanism when Abe approaches. After loading a save from after the trigger,
  the route is still passable. Repeated loads leave the puzzle completable.

#### Verification

The Windows Debug test used stock Paramonian Temple path 2. The pause menu
wrote the camera 6 checkpoint before the trigger and camera 13 checkpoint
after it. After loading, the Paramite pressed switch 119 in camera 12 and
the stopper activated switch 120. All three post-trigger loads left the
route collision clear. Older beta JSON loaded, and a stock DeathDrop
returned Abe to the named checkpoint with the manual quick-save slot empty.
The reporter's save was unavailable. Comparison used the older R.E.L.I.V.E.
implementation's source. [Execution receipt](../_boss-runs/milestone-1-save-load/story-2.json)

<a id="story-3"></a>

### Story 3 — Restore Elum after a cross-path checkpoint death

Elum can fail to respawn after Abe activates a checkpoint and dies on a different
path. Upstream labels this an original-game bug. Identify a stock Oddysee route
that crosses a path boundary after a checkpoint with Elum present. [Upstream report #832](https://github.com/AliveTeam/alive_reversing/issues/832)

#### Acceptance

- With the manual quick-save slot empty, activate a checkpoint while Elum is
  present, cross into another path, and die before reaching a newer checkpoint.
- Abe returns to the checkpoint and Elum respawns where Abe can mount him and
  continue. Same-path checkpoint deaths still restore normally.

#### Verification

The current engine passed five stock Paramonia checkpoint cases with the
manual slot empty. Path 1, camera 5, zone 30 captured one Elum. Both returned
there after a same-path DeathDrop and after dying in path 2, camera 1 with
Elum following, left behind, or mounted. Abe could mount and ride after
restoring the on-foot checkpoint. A mounted checkpoint restored Elum as
the active controller and accepted ridden movement. The existing checkpoint
serializer passed this route without an engine change. The upstream report
does not identify its original route. [Execution receipt](../_boss-runs/milestone-1-save-load/story-3.json)

<a id="story-4"></a>

### Story 4 — Verify Exoddus save and load edge cases

Verify the Exoddus reference with the same engine build used for Oddysee. Open
reports describe an intermittent mine-car crash, a crash after repeated loads
on a custom level, and off-screen workers abandoning their lever jobs after a
restore. [Mine car #35](https://github.com/AliveTeam/alive_reversing/issues/35) · [Custom level #1551](https://github.com/AliveTeam/alive_reversing/issues/1551) · [Lever workers #1124](https://github.com/AliveTeam/alive_reversing/issues/1124)

#### Acceptance

- Repeat QuikSave and QuikLoad while riding a mine car and record whether the
  car remains controllable and the game stays responsive.
- Repeat the cycle on the reported Qt-editor level when a compatible map is
  available. Record the map, engine build, and cycle count. The report provides
  a screenshot, so the original map and exact sequence may need to be recovered.
- Use the lever-worker scenario from #1124 to compare QuikLoad, named load, and
  death. Record whether the off-screen Mudokon resumes pulling the lever.
- Compare any failure with the pinned Exoddus reference and record which ones
  reproduce on the current fork. Fix and retest regressions introduced by shared
  save/load changes in this milestone.

#### Verification

- Five stock Mines path 5, camera 2 sessions produced 120 successful
  mine-car reloads. Right drove the restored car on every cycle.
- The available edited Brewery map passed 24 F5/F6 cycles. The map, save,
  and sequence for the original Qt-editor report remain unavailable.
- In the reported Brewery fixture, the pinned Exoddus build reproduced
  off-screen lever failure after QuikLoad, named load, and death. Native
  beta saves reproduced it after QuikLoad and named load. The no-load beta
  control pulled the lever at 60 frames. The beta death fixture reached
  zero health after triggering a drill and produced no healthy respawn
  observation.
- The original-save beta import exposed separate portal and UXB reference
  faults. Native beta saves were used for the lever comparison. This
  investigation changes documentation and evidence.
  [Execution receipt](../_boss-runs/milestone-1-save-load/story-4.json)

<a id="story-5"></a>

### Story 5 — Show GameSpeak button hints while a speech modifier is held

As an Oddysee player using an Xbox-style controller, I want to see the four
commands for the GameSpeak button I am holding so I can choose a line during
play without opening the training screen.

Use the supplied GameSpeak 1 mockup as the visual reference. Place Y at the
top, X at the left, B at the right, and A at the bottom on a textured diamond
backplate, with the command names outside the buttons. Use the same layout for
both sets. The visual references are local to the owner's machine at
`E:\Downloads\oddworld`, including `hint-example.png`,
`rount-backplate-example.jpg`, and `square-backplate-example.jpg`.

#### Acceptance

- Hold either GameSpeak modifier during Oddysee gameplay. The corresponding
  diagram fades in quickly and disappears when that modifier is released.
  Switching modifiers updates the labels. Holding both preserves Chant and
  displays a Chant hint instead of either set.
- With the illustrated Xbox layout, GameSpeak 1 shows **Y Hello**, **X Follow**,
  **B Angry**, and **A Wait**. GameSpeak 2 shows **Y Whistle 1**, **X Laugh**,
  **B Fart**, and **A Whistle 2**. Verify both whistle labels and all eight
  prompts against the live input mapping. Display the effective bindings
  when the game's controls are remapped.
- Press each face button while holding its modifier. The matching button
  gives the same kind of visual feedback as a highlighted main-menu button,
  and Abe performs the corresponding existing GameSpeak action.
- The overlay leaves gameplay running and preserves the timing of speech and
  Chant inputs. Verify both sets, release, switching, and the two-modifier
  combo in a Windows controller playtest. Verify it clears on pause, return
  to the title screen, and controller disconnect.

#### Verification

The Windows Release build and engine tests passed. A virtual Xbox-style
controller produced all eight expected Abe events, including the high and
low whistles. In-game captures verified the two layouts, fade, held-button
highlight, release, direct modifier switch, and Chant. The pause screen and
title map suppressed the hint, and unplugging the virtual controller cleared it.
The run used default bindings. The hint reads the remapped modifier commands
from the shared input converter.
[Execution receipt](../_boss-runs/milestone-1-gamespeak/story-5.json)

<a id="story-6"></a>

### Story 6 — Show Slig GameSpeak hints during possession

As a player controlling a possessed Slig, I want the speech hints to show
the Slig's own commands and an industrial backplate so I can choose the
right command without remembering a second set of controls.

Build on [Story 5](#story-5). Use the owner's metallic references at
`E:\Downloads\oddworld\metallic-backplate-round-example.jpg` and
`E:\Downloads\oddworld\metallic-backplate-square-example.jpg` for the
alien-metal direction. Make the in-game Slig backplate feel like worn factory
equipment, with dark, grimy metal, scuffs, and oil or soot in the seams.
Keep the ABXY buttons and labels easy to read.

#### Acceptance

- While controlling a possessed Slig, hold each GameSpeak modifier and show
  its four Slig commands using the active controller bindings. The first set
  covers **Hi**, **Here, Boy**, **Freeze**, and **Get Him**. The second covers
  **Laugh**, **Look Out**, and the two **Bullshit** variants. Verify the
  assignment of all eight commands against the Oddysee engine.
  [Slig GameSpeak dispatch](../../Source/AliveLibAO/Slig.cpp#L1454)
- The Slig uses its own industrial backplate. Both speech sets retain the
  quick fade and main-menu-style pressed-button highlight from Story 5.
  Confirm each prompt highlights the button that plays the corresponding
  Slig line.
- Verify possession and return to Abe while switching modifiers. Clear the
  Slig art and commands when control returns to Abe and show Abe's prompts
  when his modifier is held. Preserve the existing two-modifier behavior
  that ends possession when permitted. Check these transitions in a
  Windows controller playtest.

#### Verification

The Windows Release build and engine tests passed. In the RuptureFarms
controller fixture, holding both modifiers possessed the Slig and later
returned control to Abe. Each of the eight Slig commands produced the expected
event. Captures confirmed the industrial plate and that only the corresponding
face button highlighted. The right modifier showed Abe's original plate and
second set when control returned. The full Abe controller regression also passed.

The Windows tests used an SDL virtual Xbox-style controller. The test fixture
held the stock Slig in place until Abe's normal Chant took control. The game
then ran the Slig's usual speech and depossession logic.
[Execution receipt](../_boss-runs/milestone-1-gamespeak/story-6.json)

<a id="story-7"></a>

### Story 7 — Remember the three Oddysee mod preferences (MOD-01)

As a player, I want my mod choices remembered so I can keep my preferred
presentation between sessions.

#### Acceptance

Enable all three mods by default and remember each choice across relaunch and
gameplay loads.

[Implementation plan](../implementation-plans/milestone-1/mod-preferences/plan.md)

<a id="story-8"></a>

### Story 8 — Track Mudokon rescue progress by area (RES-01)

As a player, I want the tracker to represent everyone belonging to this area,
including hidden Mudokons and outcomes from earlier rooms.

#### Acceptance

Track saved, dead and remaining Mudokons across rooms and secrets in each
logical rescue area. Reconcile the roster to the original campaign’s 99 rescues,
including separate first and return RuptureFarms populations.

[Implementation plan](../implementation-plans/milestone-1/rescue-progress-by-area/plan.md)

<a id="story-9"></a>

### Story 9 — Show Mudokon rescue icons in the pause menu (RES-02)

As a player, I want to pause and see how many Mudokons I have saved, lost and
still have to rescue in this area.

#### Acceptance

See one icon per rescue in the current area. A fresh RuptureFarms shows 28
silhouettes, and the mixed example shows two saved, one dead and 25 remaining.
All 28 fit alongside existing commands. A known zero-rescue area omits the
tracker.

[Implementation plan](../implementation-plans/milestone-1/rescue-tracker-pause-menu/plan.md)

<a id="story-10"></a>

### Story 10 — Prepare four Sacred Stone variants (CHK-01)

As a player, I want checkpoints to look like recognisable objects Mudokons have
built from the materials available around them.

#### Acceptance

Use Core in Monsaic Lines, Industrial in built environments, and distinct
Paramonia and Scrabania variants. All four use the same suspended-stone
silhouette and omit face/skull emblems and gold emission.

[Implementation plan](../implementation-plans/milestone-1/sacred-stone-art/plan.md)

<a id="story-11"></a>

### Story 11 — Place Sacred Stones and activate them on contact (CHK-02)

As a player, I want to see a checkpoint before reaching it and activate it by
touching the object.

#### Acceptance

See an eligible stone before contact and activate its existing checkpoint by
touching it. The latest successfully activated stone is active, older stones are
used, and classic mode keeps the original trigger and green indicator.

[Implementation plan](../implementation-plans/milestone-1/sacred-stone-checkpoints/plan.md)

<a id="story-12"></a>

### Story 12 — Show Sacred Stone state with chanting orbs (CHK-03)

As a player, I want to recognise an unused checkpoint, the current checkpoint
and an older checkpoint from their spiritual energy.

#### Acceptance

Recognise a dormant stone by its unlit centre, the active stone by about three
dim blue chanting orbs, and a used stone by one very faint orb. The effects
follow the loaded state through camera and option changes.

[Implementation plan](../implementation-plans/milestone-1/sacred-stone-chanting-orbs/plan.md)

<a id="story-13"></a>

### Story 13 — Restore rescue and Sacred Stone state with gameplay saves (SAVE-01)

As a player, I want the new displays to describe the world I loaded, including
when I undo a rescue, death or checkpoint visit.

#### Acceptance

Restore matching counts and stone history with QuikLoad, death recovery and
supported named saves. Keep preferences across all routes and show campaign
rescue totals when exact area outcomes are unavailable.

[Implementation plan](../implementation-plans/milestone-1/mod-timeline-save-restore/plan.md)

<a id="story-14"></a>

### Story 14 — Add Mod Options and connect the three checkboxes (MOD-02)

As a player, I want to enable or disable each presentation mod from the normal
Options menu.

#### Acceptance

Enable or disable Sacred Stone Checkpoints, Speech Command Hints and Mudokon
Rescue Tracker independently from Options. Verify all eight combinations,
keyboard/controller navigation and persistence.

[Implementation plan](../implementation-plans/milestone-1/mod-options-menu/plan.md)

<a id="story-15"></a>

### Story 15 - Enable or disable controller rumble

As an Oddysee player using a gamepad, I want to feel gameplay events through
controller rumble and be able to turn vibration off.

- A rumble-capable controller responds to gameplay shake when vibration is enabled.
- Mod Options shows a controller rumble toggle that persists across launches.
- Turning vibration off stops active motors. A controller without rumble and a
  missing haptics subsystem do not prevent startup or normal input.
- Exoddus keeps its existing rumble behavior.

Debug and Release builds passed. The stock Oddysee fixture verified motor commands and disconnect using an SDL virtual controller.

[Implementation and evidence](../implementation-plans/oddysee-gameplay-fixes/plan.md)

<a id="story-16"></a>

### Story 16 — Let Abe slap Mudokons in Oddysee (AO-SLAP-01)

As an Oddysee player, I want Abe to slap a nearby Mudokon so that I can use
that interaction when I enable it in Mod Options.

#### Acceptance

- With **Mudokon Slap** enabled, a standing, player-controlled Abe can hold
  mapped Run and tap mapped Action to slap one ordinary Mudokon or eligible
  Slig within reach. A Slig can be hit while asleep or from either side.
  It falls, gets up on alert, and responds to Abe if it can see him.
  Holding the input produces one slap.
- Contact lands on animation frame 5. A worker loses 7.7% of full health and
  dies if enough hits land before recovery. A surviving worker gets back up,
  gives one angry vocal reaction after Abe stops, and remains available to
  follow, wait and enter a portal.
- The chord plays the swing when no target or existing interaction claims
  the press. A live Slog, Scrab or Paramite within reach keeps the existing
  Action fallback when there is no eligible slap target.
- Action prioritizes existing interactions. A target behind Abe, out of reach,
  behind a barrier, at a different scale or occupied by a scripted task cannot
  be hit. If the target moves out of reach during the swing, Abe misses.
- The option defaults off for new and existing settings, persists across
  launches and applies independently of saves. The `all-mods` profile enables
  it, and the `vanilla` profile retains stock Action behavior.
- QuikSave, QuikLoad, named saves and checkpoint recovery leave Abe and the
  Mudokon playable. Loading restores worker damage and rescue counts from the
  snapshot without repeating a slap. Existing mine, lever, GameSpeak and
  Exoddus behavior is preserved.

[Backlog source](../backlog/backlog-1.md#ao-slap-01--let-abe-slap-mudokons-in-oddysee) · [Implementation plan](../implementation-plans/milestone-1/16-abe-mudokon-slap/plan.md)

<a id="story-17"></a>

### Story 17 — Sort named saves on the Oddysee Load screen

As an Oddysee player, I want to cycle the sort order of my named saves so I
can quickly find a save by name or by when I last saved.

The Load screen shows save names and modification times, with **Load** and
**Exit** along the bottom and **Sort** on the upper-left rim.
[Load menu](../../Source/AliveLibAO/MainMenu.cpp#L1443) · [Named save list](../../Source/AliveLibAO/SaveGame.cpp#L748)

[Implementation plan](../implementation-plans/milestone-1/oddysee-save-sort/plan.md)

#### Acceptance

- Add a **Sort** control on the upper-left stone rim shown in the sketch,
  aligned above **Load**. Match the existing **Load** and **Exit** lettering
  and button hints. Keep the active mode visible beside **Sort** as **A-Z**,
  **Newest first**, or **Oldest first**. Keep **Load** and **Exit** in their
  current bottom positions.
- Press **X** on an Xbox-style gamepad or **S** on the keyboard to advance one
  mode. Show the hint for the active input device. Route gamepad X to sorting
  on this screen, where it currently also confirms a load. **A** and **Enter**
  still select a save, and the existing Back inputs return to the main menu.
- Cycle **Alphabetically → Newest first → Oldest first → Alphabetically**.
  Reorder the list immediately and keep the same save highlighted. Date modes
  use the modification time displayed on each row and break ties alphabetically.
  Keep a paired native and retail save as one entry with the existing timestamp
  rule.
- Remember the chosen order in the local settings across leaving and reopening
  the screen and across game restarts. Use **Alphabetically** when no valid
  preference has been saved.
- Verify the layout and hints with keyboard and gamepad. Use staged saves whose
  names and modification times give different orders, with one timestamp tie
  and one paired save. Cycle through all three modes, reopen the screen, relaunch
  the game, and load the highlighted save. Check empty and single-save lists.

<a id="story-18"></a>

### Story 18 — Give Abe separate Possession and Spirit Chants

As an Oddysee player, I want to choose when Abe uses a Spirit Ring or a
Shrykull charge so I can possess a Slig or solve a chant puzzle and save the
power for another room. I can switch back to classic chanting in Mod Options.
The current gamepad mapping sends shoulder-button combinations to the same
chant action.
[Gamepad chant mapping](../../Source/AliveLibAE/Input.cpp#L878) ·
[Oddysee chant behavior](../../Source/AliveLibAO/Abe.cpp#L3606)

[Implementation plan](../implementation-plans/milestone-1/separate-chant-controls/plan.md)

#### Acceptance

Mod Options offers a **Separate Chant Controls** checkbox. It defaults off
for new settings and settings that predate the option. The choice persists
across relaunches and applies independently of saves. The `all-mods` profile
enables it and the `vanilla` profile disables it. With the option off, Oddysee
uses its existing chant behavior and input bindings, including the shoulder
combinations accepted before this mod.

With **Separate Chant Controls** on, the following rules apply.

- **Possession Chant** uses both triggers (`LT + RT` / `L2 + R2`). It performs
  ordinary chant interactions, including possession, bird portals and chime
  locks. A held red Spirit Ring or blue Shrykull charge stays available, subject
  to its existing lifetime.
- **Spirit Chant** uses both bumpers (`LB + RB` / `L1 + R1`). It releases a held
  red Spirit Ring or transforms Abe into Shrykull using the existing power
  rules. After the ring release or the return from Shrykull, Abe continues with
  a Possession Chant if the input is still held. With no power held, Spirit
  Chant starts a Possession Chant immediately. One hold activates the power at
  most once, including when Shrykull finds no target and the charge is retained.
- Only the two designated shoulder pairs start a gamepad chant. Mixed pairs
  and combinations of three or four shoulder buttons do not start a chant.
  Changing the buttons during a Possession Chant cannot turn it into a Spirit
  Chant. The existing keyboard Chant binding uses Spirit Chant.

Verify both chords in staged Oddysee gameplay with a red ring, a blue charge
and no power. Use an ordinary chant interaction to confirm the power remains
available after Possession Chant, then use Spirit Chant to spend it. Check
the held-input handoff, a Shrykull transformation with no target, and mixed and
overlapping inputs. Toggle the option from Mod Options and verify classic
chanting returns, including a mixed shoulder pair and the original handling of
held powers. Check that the preference survives a relaunch and a gameplay load,
that both profiles apply their expected settings, and that Exoddus retains its
existing controls.

The Windows Debug build, engine tests, and two-profile named-restore verifier
passed. Staged SDL virtual-controller runs verified possession, portals, chime
locks, power use, and QuikLoad during an active chant. The implementation plan
records the cases exercised and the remaining verification.

<a id="story-19"></a>

### Story 19 — Let Abe kill bats with rocks and grenades

As an Oddysee player, I want to clear bats with a well-aimed throw or a timed
grenade blast so I can trade a limited item and the risk of an explosion for
a safer crossing. A rock kill in the Stockyards of *New ’n’ Tasty* is the
reference for the bat’s death reaction.
[Rockin’ Mudokon achievement](https://steamcommunity.com/achievements/314660) ·
[Stockyards footage](https://www.youtube.com/watch?v=BXSZEb2WYAY)

[Implementation plan](../implementation-plans/milestone-1/killable-bats/plan.md)

#### Acceptance

- Mod Options offers a **Bats Can Be Killed** checkbox. It starts checked for
  new settings and settings that predate the option. The choice persists
  across relaunches and applies independently of saves. The `all-mods` profile
  enables it, and the `vanilla` profile disables it. Turning it off restores
  the original bat behavior for both projectile impacts and explosions.
- With the option on, a thrown rock or grenade that directly hits a live bat
  bounces off and kills it on impact. The grenade continues on its existing
  fuse, and the throw uses the normal inventory rules. A killed bat stops
  chasing and biting immediately.
- An explosion kills live bats within its existing damage area, including when
  a timed grenade detonates near a bat without making contact. The explosion
  still presents the usual danger to Abe.
- Check the reference footage frame by frame during implementation to confirm
  whether the bat falls or vanishes in a burst. Give the Oddysee bat a matching
  death reaction using the fork’s existing effects where suitable.
- Verify a direct hit with each projectile, a near-miss whose timed blast kills
  the bat, and a blast outside damage range that leaves it alive. Exercise
  airborne and ground blasts. Show that killing a bat clears the hazard on a
  staged crossing and that a grenade can still harm Abe. Repeat the impact and
  blast checks with the option off, and verify the checkbox persists after a
  relaunch.

Staged Windows checks covered direct rock and grenade hits, the grenade fuse,
both blast paths, pursuit, and settings persistence. The bat uses a short
Oddysee smoke effect pending frame-level verification of the reference clip.

<a id="story-20"></a>

### Story 20 — Let a possessed Slig knock Abe down

As an Oddysee player, I want a possessed Slig's Beat move to connect with
Abe so that striking his body breaks the chant and puts him in danger from
the guard he was controlling. Beat checks for worker Mudokons and then Abe
when the swing lands. [Slig Beat motion](../../Source/AliveLibAO/Slig.cpp#L3900)

[Implementation plan](../implementation-plans/milestone-1/slig-beat-on-abe/plan.md)

#### Acceptance

- **Slig Beat on Abe** in Oddysee's Mod Options defaults to On, including
  for existing settings that lack the option. The setting persists across
  launches and save loads. Turn it Off to restore the original behavior
  where Beat leaves Abe and the possession alone. The `all-mods` test
  profile enables it and `vanilla` disables it.
- With the option on, when a player-controlled Slig lands Beat on Abe,
  Abe falls and recovers the same way a worker Mudokon does when an
  AI-controlled Slig beats them. The impact breaks Abe's chant and
  immediately returns player control to Abe in his knocked-down state.
- The same Slig survives the end of possession and immediately returns to
  AI control, on alert and aware of Abe's location. Its normal enemy
  behavior determines whether and when it shoots. Abe can be shot if he
  stays exposed.
- A swing that misses Abe leaves his chant and possession intact. The
  Slig's Beat still behaves as before when it hits a worker Mudokon.

Verify a direct hit and a miss in staged Oddysee gameplay. For the hit,
observe Abe's fall, the interrupted chant, the return of player control,
and the Slig's transition back to AI. Leave Abe exposed in one run to
confirm that the Slig can shoot using its normal rules. Compare Abe's
knockdown with the worker's stock Beat reaction. Repeat the hit attempt
with the option off and verify that the choice survives a relaunch.

## Dependencies

Use the verified Windows beta-based build with staged Steam data. Milestone 1
owns story status. Upstream issues provide the source reports.

| Story | Prerequisite and sequencing |
| --- | --- |
| 1 | Use the playable Oddysee build and the pinned Exoddus reference. |
| 2 | Reproduce on the playable fork before changing the named-load path. A comparable save can be created from local Oddysee data. |
| 3 | Establish the checkpoint-only behavior on a stock Oddysee route. Verify it again if Story 1 changes checkpoint or death behavior. |
| 4 | Run the current engine with staged Exoddus data. Check these cases when Story 1 or another fix changes shared save/load code. The custom-level case needs a compatible map. |
| 5 | Use the playable Windows Oddysee build, an Xbox-style controller, and the owner's reference art. Can proceed independently of Stories 1–4. |
| 6 | Depends on Story 5's overlay. Verify in a playable Oddysee scene with a possessable Slig. |
| 7 | Start with the fork’s existing INI settings. |
| 8 | Start with staged original Steam map data. |
| 9 | After Stories 7 and 8. Rough face and skull references are available. Check the final icons at pause-menu scale. |
| 10 | Start with the two preserved checkpoint references. |
| 11 | After Stories 7 and 10. Verify against the stock ContinuePoint inventory. |
| 12 | After Story 11 exposes the anchor and logical state. |
| 13 | After Stories 8 and 11 expose their timeline state. Use Story 1’s existing save routes. |
| 14 | After Stories 7, 9, 11 and 12. Reuse the hints from Stories 5 and 6. |
| 16 | Reuse the preferences and menu from Stories 7 and 14, the save routes from Story 1 and the Milestone 2 gameplay harness. |
| 17 | Reuse the existing named-save list and local settings. Test with staged Oddysee saves and an Xbox-style controller. |
| 18 | Reuse the preferences and menu from Stories 7 and 14. Use the playable Oddysee build and staged controller fixtures with a red Spirit Ring and a blue Shrykull charge. Use staged Exoddus data for the shared-input regression check. |
| 19 | Reuse the preferences and menu from Stories 7 and 14. Use staged Oddysee fixtures with live bats, rocks and grenades. Check the *New ’n’ Tasty* footage before choosing the death effect. |
| 20 | Reuse the preferences and menu from Stories 7 and 14. Use the existing Beat move and possession flow in a staged room with a possessable Slig and a worker Mudokon for comparison. |

The Oddysee cases can be reproduced independently on the current build. The
scope of each fix depends on the reproduction and which behavior the reference
build shows.

Stories 7, 8 and 10 can start independently. Use fixtures for presentation work
while the corresponding model or placement work is underway. Story 13 is a
release prerequisite for the rescue tracker and Sacred Stones. Before release,
run the combined save lifecycle, camera and pause checks with the full set of
mod preferences. The older save parity goals and evidence remain in Story 1.

## Milestone verification on 29 November 2026

- Story 1. Stock gameplay replay verified mid-hop QuikLoad and death recovery,
  later checkpoint replacement, Restart Path, deferred F5 and Elum recovery.
  R.E.L.I.V.E. read and wrote stock PC saves, including Load → Save As, and
  the independent byte check matched the original checksum and stock BLY
  ordering. Named JSON and stock PC .sav restored Elum and mounted movement,
  including a fresh R.E.L.I.V.E. launch. The original Steam executable
  round trip remains open.
- Story 4. The edited Brewery replay repeated 24 QuikLoads and reproduced the
  prior quick and named lever behavior. The corrected death fixture observed
  Abe die and the diagnostic then observed a movie modal and camera change. A healthy restore was not observed. The original screenshot-only
  custom-level report supplies no map or save.
- Stories 7, 9 and 14. Keyboard and virtual Xbox replays covered all eight
  Mod Options combinations, relaunch, gameplay loads and hiding hints while
  GameSpeak still worked. Pause captures verified fresh, mixed, scaled, empty
  and legacy tracker states.
- Story 8. Stock data reconciled to 99 eligible Mudokons. A live portal and
  fatal-pit replay verified 2/1/25, secret-room revisits, the Stockyard loss
  trigger and the separate Zulag 1 roster.
- Stories 10–12. SDL3 captured all four Sacred Stone variants and all three
  orb states. The stock audit placed 96 reachable checkpoints across 97 TLVs.
  The other TLV is an off-camera Scrabania duplicate with a reachable
  same-zone partner. Tests covered contact, classic mode and mounted recovery.
- Story 13. Replays covered F6, pause QuikLoad, death, Restart Path, named
  loading and incomplete legacy data. A real capture during rescue and death
  teardown kept terminal actors absent and campaign counts correct on repeat
  named loads.

[Run evidence](../_boss-runs/milestone-1-outstanding/briefing.md) ·
[Verified local implementation receipt](../_boss-runs/milestone-1-outstanding/local-implementation.json)
