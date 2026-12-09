# Implementation plan — Sort named saves on the Oddysee Load screen

[Milestone 1, Story 17](../../../milestones/milestone-1.md#story-17) owns
delivery status. The owner's sketch sets the approximate placement on the
upper-left stone rim. The existing **Load** and **Exit** controls set the
visual treatment.

## Objective

Let the player cycle **Alphabetically → Newest first → Oldest first → Alphabetically**
with **X** on an Xbox-style controller or **S** on the keyboard. Show the
selected order continuously, keep the highlighted save selected when it moves,
and restore the preference on the next visit or launch.

## Layout and lettering

- Put the input hint directly above the **Load** hint, starting at the current
  horizontal anchor of `62` in menu coordinates. Place it around y=34 in the
  640×240 framebuffer, following the sketch's position on the upper-left stone
  rim. Adjust the final y against the rendered stonework. Leave room for the
  center scroll arrow and the list at its highest scroll position.
- Draw **SORT** to the right of the hint, with a smaller mode label alongside
  it. Use **A-Z**, **Newest first**, and **Oldest first**. The smaller label
  changes immediately with each press and remains visible when browsing.
- **Load** and **Exit** are part of the camera artwork. Match their near-black
  warm lettering, size, weight and subtle edge treatment by comparing with a
  game capture. Use the existing Oddysee font and input-hint rendering, and draw
  the new lettering in screen space above the foreground mask. Fit the widest
  mode label in the stone-rim area. Use the menu's existing feedback when the
  player presses Sort. [Load menu render](../../../../Source/AliveLibAO/MainMenu.cpp#L1479) ·
  [Input-hint drawing](../../../../Source/AliveLibAO/MainMenu.cpp#L3589)

## Implementation

1. **Keep raw timestamps with menu rows.** Enumerate through
   `SaveGame::ListNamedSaves` as the menu opens. Keep each row's save stem and
   numeric last-write time alongside its formatted date. Use the existing
   case-insensitive name order for A-Z and as the tiebreaker for equal dates.
   Date order uses the same time displayed on the row, including the existing
   newer timestamp for paired JSON and retail files. Apply the chosen order
   in the Load screen. [Named-save enumeration](../../../../Source/AliveLibAO/SaveGame.cpp#L748)
2. **Change order and selection in one update.** Resolve the highlighted
   save's stem before sorting, find it in the reordered rows, then update both
   menu selection indices and reset the scrolling offset and velocity. Keep
   the current list empty when there are no saves. The selected row should be
   ready to load even if the player cycles during a scroll animation. [Load menu initialization](../../../../Source/AliveLibAO/MainMenu.cpp#L1443) ·
   [Selected save dispatch](../../../../Source/AliveLibAO/MainMenu.cpp#L3105)
3. **Handle Sort before Load.** Resolve keyboard S and the controller's west
   face button through the existing input sampling. The current mixed
   `eDoAction` also includes keyboard Ctrl and can be remapped. Distinguish
   keyboard and physical controller input for this menu action. Route X
   exclusively to Sort on this screen, even with gameplay bindings remapped.
   Sample the physical controls alongside mapped actions so the Sort edge
   consumes the same menu update. Let the explicit Back input take precedence.
   Preserve A and Enter for Load and the existing Exit inputs. Draw the hint
   for the active input device. [Load input handling](../../../../Source/AliveLibAO/MainMenu.cpp#L3263) ·
   [SDL controller sampling](../../../../Source/AliveLibAE/Input.cpp#L194)
4. **Persist the mode in local settings.** Read a dedicated value such as
   `[OddyseeLoad] sort_order` on entry, with `alphabetical`, `newest` and
   `oldest` as accepted values. Fall back to alphabetical for a missing or
   invalid value. On a Sort press, update the live order and merge that key
   into the latest `relive.ini` using the existing settings API. If the
   write fails, the current list stays usable with its live order. [Settings API](../../../../Source/relive_lib/ResourceManagerWrapper.cpp#L50)

## Verification and continuity

- Stage stock Oddysee data and disposable saves. Include names with dates
  whose chronological order differs from A-Z, a timestamp tie, a paired
  native and retail save, an empty list, and a single-save list.
- Capture before and after frames through the game renderer. Check both input
  hints, all three mode labels, and the spacing against the owner's sketch
  and the existing control lettering. Include the longest mode label and a
  scrolled list to verify legibility and clearance from the center arrow.
- On keyboard and an Xbox-style controller, press and hold Sort, cycle all
  three modes, sort while scrolling, and confirm the same highlighted save.
  Check that X makes one change per press and leaves the menu open, that A and
  Enter load, and that the existing Exit inputs still work. Check X after
  remapping gameplay controls.
- Leave and reopen Load, then restart using the same staged settings. Verify
  the remembered mode and its label. Check missing, invalid and unwritable
  settings and verify that saving the new key preserves existing values.
- Run the Windows Debug build, engine tests and whitespace check. Use the
  normal input paths for the staged menu checks. [Project commands](../../../../AGENTS.md#commands-and-constraints)

## Verification record

- Seven keyboard replays with the regular Windows Debug executable checked
  the missing preference, held S, selection and Enter, reopening with Escape,
  restarting, an invalid setting, a read-only settings file, and empty and
  single-save lists. The read-only case kept the new order live and preserved
  the existing file. The selected save loaded Paramonia path 1, camera 5 after
  sorting. After restart, the oldest row loaded Scrabania path 9, camera 1.
- Two SDL virtual Xbox controller replays checked the complete cycle using
  default controls and with both Jump and Throw mapped to X. The initial
  replay reproduced a second-frame Load while holding X. Sampling Sort with
  mapped actions fixed it. The replays confirmed one change per press during
  scrolling, stable selection, Y to exit, and A to load the same save.
- Verified the full row order at each step. Alpha and Delta shared the same
  displayed timestamp and stayed alphabetical on the tie. Delta appeared once
  and took its timestamp from the newer retail file.
- The 640×240 framebuffer captures confirmed the S and X hints align with the
  Load hint and that all three labels fit before the center arrow. Staged
  replay scripts, row logs, and captures are under `build/playtests/oddysee-save-sort`.
- The Windows Debug game and engine tests built successfully, all 154 enabled
  engine tests passed, and the Oddysee gameplay harness self-test passed.
