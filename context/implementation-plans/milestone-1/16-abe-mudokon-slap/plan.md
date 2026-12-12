# Implementation plan — Let Abe slap Mudokons in Oddysee

## Follow-up — Exoddus-style impact and reactions

- Keep the optional Run + Action swing and retime its windup so the contact
  pose, hit sound and reaction line up on frame 5. Earlier controller recordings
  retain their original impact timing and reactions.
- Allow hits on sleeping and waking Sligs and on grounded Sligs preparing to
  shoot or shooting. The guard goes on alert at impact and plays the fall and
  get-up in place. On recovery it uses normal sight and shooting rules, turning
  to search if it has not spotted Abe.
- A worker loses 7.7% of full health on each hit. Slap damage recovers five
  seconds after the last hit at the normal tick rate. The angry voice plays
  once after the worker gets up and gets a break from slaps. A fatal hit
  uses the worker's ordinary death and rescue bookkeeping.
- Save and restore the worker's accumulated slap damage and its timers
  with the optional save record extension. Older records still load.
- Windows Debug verification passed 154 engine tests and 16 staged gameplay
  checks in RuptureFarms. The traces captured frame-5 contact, front and rear
  hits, a sleeping Slig hit, alert and shooting responses, a hidden Abe, one
  angry line after two hits, the fatal thirteenth hit, QuikLoad of an injured
  worker and stock lever priority. The controller fixture checked the
  preference markers for the current move and earlier variants.

## Follow-up — Empty swings and knockdowns

- Allow a standing Run + Action swing without a target after checking stock
  interactions. A live Slog, Scrab or Paramite within slap reach keeps the
  previous fallback if there is no target. Older recordings retain their
  original binding and three-frame worker reaction.
- Select ordinary Mudokons and grounded, unpossessed Sligs in supported
  standing or moving states. Play each actor's full stock fall and get-up
  animations in place, then resume its behavior.
- Defer manual QuikSave during either reaction. Checkpoint snapshots keep
  the actor's underlying motion and frame so a restore resumes ordinary play.
- A staged Oddysee run exercised empty swings, Action alone, a nearby Slog
  and one hit on each target type. Both targets reached the end of their
  fall and get-up animations with full health. QuikSave stayed unavailable
  during both reactions and became available after recovery. Holding the
  chord produced one swing.

## Metadata

- Feature story `AO-SLAP-01`, Milestone 1 Story 16. Draft dated 9 December 2026.
- Repository owner Jarryd Adaens. Planning baseline `20ae4df33`.
- Delivery status and acceptance live in [Story 16](../../../milestones/milestone-1.md#story-16).

## Linked context

- [Backlog source](../../../backlog/backlog-1.md#ao-slap-01--let-abe-slap-mudokons-in-oddysee)
- [Oddysee mod design](../../../design.md#oddysee-mods) and [Mod Options plan](../mod-options-menu/plan.md)
- [Preference storage](../mod-preferences/plan.md) and [Oddysee QuikSave plan](../oddysee-quiksave/plan.md)
- [Gameplay harness intake](../../../dictations-tier-0/2026-12-03_oddworld-testing-harness.md#65-new-mods-must-actually-be-exercised) and [staged gameplay verifier](../../../../harness/oddysee-gameplay/README.md)

## CER

| Axis | Draft estimate | Rationale |
| --- | --- | --- |
| Complexity | 5/10 | The new move crosses Action dispatch, animation, Mudokon state and save boundaries. Existing mod preference and input paths give it a clear entry point. |
| Effort | 4/10 | The expected work is one move, one reaction, one menu option and staged regression checks. Re-estimate if the animation audit finds an asset gap. |
| Risk | 4/10 | Input conflicts or a worker stuck in a reaction can interrupt progress. Mid-action saves can also repeat a hit. |

Route as a single AO gameplay story. Start with the animation and input audit, then review the state transitions and verify them in a staged Windows build.

## Initial objective and scope

Give standing, player-controlled Abe an optional close-range slap against one ordinary Mudokon. Hold mapped Run and tap mapped Action when an existing interaction has no claim on the press. Provide a brief nonlethal reaction and return both characters to normal play.

## Initial exclusions

Enemy slaps, mounted or airborne slaps, new GameSpeak commands and Exoddus-style emotion systems are separate feature candidates. The supported recipient is a normal Oddysee worker whose current state can safely accept a brief reaction.

## Current understanding

- [Oddysee Abe](../../../../Source/AliveLibAO/Abe.cpp) uses the pressed Action input in idle and routes it through `HandleDoAction`. That handler checks Elum, wells, levers and Boom Machines before its shrug fallback. `PickUpThrowabe_Or_PressBomb` and `Motion_127_SlapBomb` already serve pickups and timed mines.
- [Oddysee Abe's motion and animation tables](../../../../Source/AliveLibAO/Abe.hpp) and [AO named-save motion mapping](../../../../Source/relive_lib/data_conversion/AOSaveSerialization.hpp) use existing motion identities. [Animation conversion metadata](../../../../Source/relive_lib/data_conversion/AnimConversionInfo.cpp) lists `Mudokon_Punch` for Exoddus. Verify what the stock AO data can actually play before choosing a motion resource.
- [Exoddus Abe's `Motion_62_Punch_454750`](../../../../Source/AliveLibAE/Abe.cpp) illustrates a facing-relative hit at a specific animation frame. Its broader target list and [Mudokon emotion reactions](../../../../Source/AliveLibAE/Mudokon.cpp) are outside the AO story. [Oddysee Mudokon](../../../../Source/AliveLibAO/Mudokon.cpp) uses `VTakeDamage` for hazard and combat reactions, including paths that record deaths. Add a dedicated nonlethal entry point for this interaction.
- [AO preferences](../../../../Source/AliveLibAO/ModPreferences.cpp) feed [Mod Options](../../../../Source/AliveLibAO/MainMenu.cpp) and the test profile overrides. [Runtime profile records](../../../../Source/relive_lib/ResourceManagerWrapper.cpp) and the [harness verifier](../../../../harness/oddysee-gameplay/run.py) enumerate effective preferences. [Controller recording](../../../../Source/AliveLibAO/ControllerRecording.cpp) uses a bit mask for gameplay settings that also needs a compatibility check.
- [QuikSave](../../../../Source/AliveLibAO/QuikSave.cpp) captures Abe's motion and object state. [The pause menu](../../../../Source/AliveLibAO/PauseMenu.cpp) services deferred keyboard save and load requests through the existing eligibility check. Named saves and Restart Path use checkpoint state, while the active INI preferences remain independent of the timeline.

## Dependencies and questions

| Question | Working assumption | Confirmation needed |
| --- | --- | --- |
| Which control and default should ship? | Hold mapped Run and tap mapped Action as a fallback, with the option off when its INI key is missing. | Confirm keyboard and controller priority in a staged room where a worker and an actionable object overlap. |
| Which animation and impact frame fit Oddysee? | Use a compatible resource available from the player's stock AO data if one reads clearly. | Verify resource availability, impact frame and rendering at both scales. If the audit finds no suitable asset, record the gap for an original animation before wiring the player-facing move. |
| Which Mudokon states accept a hit? | Ordinary workers in safe standing states. Exclude ring or lift operators and Mudokons in scripted, airborne, fatal or rescue transitions for this first version. | Check the AO worker's idle, follow and wait paths and find a reaction that returns control to the existing brain without altering its role. |

## Execution steps

1. **Establish a baseline.** Select a staged RuptureFarms camera with a normal worker and one with an existing Action target. Record the stock Action priority and worker state. Audit AO animation availability, frame boundaries and the existing resource pins. Use Exoddus as a behavior reference.
2. **Expose the option.** Add `Mudokon Slap` to AO `ModPreferences` and the existing menu. Preserve older INI settings and add the flag to `ForTestProfile`, runtime profile readback and harness expectations. Carry the flag in the controller recording settings using a compatible representation that interprets older recordings as disabled. Check menu layout and keyboard/controller navigation.
3. **Wire the move.** Add the AO slap motion and its asset mapping without renumbering existing motions. Select an eligible target only from the final fallback of `HandleDoAction` when the option is enabled and Run is held. Record the binding rule with the controller preferences so older captures replay their original Action-only behavior. Revalidate the target on the impact frame for level, path, camera, scale, range, facing, blockers and worker state. Use deterministic selection when workers overlap. Apply one reaction per press, including when an animation frame is held, and return Abe to idle after a hit or miss.
4. **Protect worker and save state.** Keep health, portal eligibility, attachment and rescue bookkeeping intact. Reuse the worker's safe reaction or presentation path and let existing behavior resume after it. Prefer treating the brief slap as a transient action and using the existing deferred QuikSave gate until the move and any unsaved worker reaction have settled. Check the corresponding QuikLoad behavior at that boundary. If the chosen motion can still appear in a captured state, preserve existing motion IDs and restore or normalize it without dispatching a second hit. Preserve the original named-save layout and local preference across all restore routes.
5. **Verify and record.** Run the Windows checks and the scenarios below, then update Story 16 and this plan with evidence and any remaining limitations.

## Validation

### Automated checks

- Run the [documented Windows Debug build, engine tests and diff check](../../../../AGENTS.md#commands-and-constraints). Cover the missing preference key, true/false round-trip, preservation of unrelated keys and both profile overrides alongside [ModPreferencesTests](../../../../Source/relive_lib/tests/ModPreferencesTests.cpp).
- Stage a disposable AO save with `Scripts/StagePlaytest.ps1 -Game AO`. Replay matching Action inputs in `all-mods` and `vanilla`. Record the option readback, Abe motion, one impact event, worker reaction and rescue totals. Exercise a miss after the target moves, an overlapping worker pair, a blocked or wrong-scale target, and a worker near a stock Action target.
- Exercise QuikSave before and through a slap, repeated QuikLoad, named reload and checkpoint recovery. Confirm the original checkpoint behavior and compatible settings on old saves and recordings. If shared code changes, exercise Exoddus Action and quick save/load as well.

### Manual checks

1. Enable and disable the option from Mod Options using keyboard and controller. Relaunch and verify persistence.
2. Check both facing directions and permitted scales with an ordinary worker. Test Action alone, then hold Run and press and hold Action. Release Action and press it again with Run still held. Observe the reaction and confirm the worker can follow, wait and be rescued.
3. Use stock Action interactions beside workers and exercise GameSpeak, pickup and timed-mine interaction. Verify feedback and timing in a rendered build.

### Acceptance criteria

Use the [observable acceptance checks in Story 16](../../../milestones/milestone-1.md#story-16). Retain the same-profile control inputs and record the build revision, room, settings and frame-level outcome for the new move and its save boundaries.

## Risk mitigation

| Risk | Mitigation |
| --- | --- |
| A slap steals an existing Action press | Keep it at the idle Action fallback and test stock interactions beside an eligible target in both profiles. |
| A worker loses progress or reacts during a scripted sequence | Restrict eligibility to safe worker states and test rescue after a hit, including the exact counter changes at the portal. |
| Animation cadence or reload duplicates a hit | Use a single-hit latch or crossing check, revalidate the target at impact, and stage both sides of the hit boundary. |
| AO asset availability differs by camera or distribution | Verify stock resource availability and pinning before choosing the motion. Capture output at both scales and from a fresh staged launch. |

## Evidence and references

Planning evidence is the source inspection at `20ae4df33` and the harness intake linked above. Runtime timing, asset suitability and save behavior are verification work for implementation.

### Windows implementation and staged verification

- The move uses the stock Oddysee standing swing, with impact on frame index
  3. The slap has its own motion ID and bypasses projectile release. The worker
  uses the first three frames of its existing flinch, then resumes the prior
  motion and brain state.
- In RuptureFarms P15C4, Action originally shrugged beside the worker. The
  candidate landed one hit during a held press in both directions. A staged
  half-scale variant also hit. A second press landed a second hit. The target
  escaped when moved during the windup. The nearest eligible worker won an
  overlap, and walls, range, facing and the other scale blocked the hit.
- The worker kept full health and the same rescue and casualty totals. After
  the slap it accepted Follow and Wait. A staged worker portal added exactly
  one rescue and zero casualties. A nearby eligible worker did not displace
  the stock lever Action in RuptureFarms P18C5.
- Staged Slig, Paramite, sleeping and awake Slog, Scrab, Elum, ring Mudokon
  and lift Mudokon kept their health and their existing Action behavior.
  Aligning Abe with idle Elum still started the stock mount.
- The manual save and load requests deferred across the transient motion.
  Repeated F6 restored the prior snapshots without an extra hit. The
  Windows Debug engine suite passed all 154 enabled tests, and the Oddysee
  profile verifier self-test passed.
- In the native Mod Options screen, keyboard input enabled the default-off
  setting. The next launch read the enabled setting, and a virtual Xbox
  controller disabled it through the same menu.

### Run + Action follow-up

- The original build slapped the worker on Action alone. The updated keyboard
  replays confirmed that Action alone, Run alone, and pressing Run after Action
  produce no slap. Holding Run and tapping Action produced one slap per press
  with the default bindings and with both keys remapped. The lever worked with
  Action alone and with Run held.
- A virtual Xbox controller produced the same slap and lever outcomes with
  default RB + X and remapped LB + B. The disposable SDL observer allowed
  input while the test window was unfocused.
- All 23 staged slap regression checks passed, including the worker's rescue
  and QuikSave/QuikLoad through the animation. A sealed controller checkpoint
  replayed with the disabled, legacy Action-only, and Run + Action preference
  markers. Playback rejected inconsistent settings. All 154 enabled engine
  tests and the Oddysee gameplay harness self-test passed.
