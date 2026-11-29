# Oddworld: Abe’s Oddysee — Mod Design and Implementation Stories

**Date:** 29 November 2026  
**Target:** The owner’s current R.E.L.I.V.E. fork for the original Abe’s Oddysee  
**Purpose:** An implementation handoff for coding agents. Each story is a discrete unit of work with dependencies and observable acceptance criteria.

## 1. Outcome and scope

Deliver three player-selectable enhancements:

1. A pause-menu Mudokon rescue tracker, using one small icon per rescuable Mudokon in the current area.
2. Physical Sacred Stone checkpoints, built from local materials and animated with blue Mudokon chanting energy.
3. A **Mod Options** submenu containing checkboxes for Sacred Stone checkpoints, the existing speech-command hints, and the rescue tracker.

The owner reports that **speech hints and QuikSave/QuikLoad already work**. Integrate with those implementations. The attached QuikSave plan is background context, not an instruction to rebuild that feature or reset the working branch to its older upstream revision. [Q1]

This document specifies behaviour and art direction. The current checkout, save formats, map identities and available art resources have not been inspected for this document. Agents must resolve those implementation details against the working fork.

### Authority and corrections

The latest written requirements override the earlier generated concept sheet:

- Use **four** checkpoint variants. The separate Monsaic Lines variant is discarded; Monsaic Lines uses the **Core Sacred Stone**.
- Checkpoints activate through **Abe’s physical contact**, not a new button press, chanting requirement or general proximity prompt.
- Energy resembles the existing **Mudokon chanting orbs**.
- An active checkpoint has approximately **three** moving orbs; a previously activated checkpoint has **one very faint** orb.
- The orbs cast a **dim blue** light onto the central sacred stone.
- **No golden emission and no Mudokon face/skull icons on checkpoints.**
- Yellow face and death/skull artwork belong to the rescue tracker.

### Working defaults

These complete details that were not explicitly dictated. They are implementation defaults for this handoff, rather than additional owner-approved features.

| Detail | Default |
| --- | --- |
| Initial settings | All three mods enabled |
| Settings lifetime | Persist between game sessions |
| Applying settings | Apply on leaving the submenu/resuming the parent view, without restarting |
| Unused checkpoint | No orbs or emitted light |
| Tracker order | Saved icons, then dead icons, then remaining silhouettes |
| Tracker layout | Compact wrapping rows; choose column count from available pause-menu space |
| Areas with zero rescues | Omit the tracker block |
| Stockyard visual variants | Industrial in factory structures; Core in natural surroundings, selected through explicit placement data |

The existing QuikSave feature, GameSpeak controls and unrelated bug fixes are outside these checkboxes’ scope.

## 2. Story index and dependencies

| ID | Discrete deliverable | Dependencies |
| --- | --- | --- |
| MOD-01 | Persistent settings for the three mods | Existing configuration system |
| RES-01 | Reliable rescue progress for each logical area | Current map and gameplay-state inspection |
| RES-02 | Pause-menu rescue icon display | RES-01, MOD-01 |
| CHK-01 | Four usable Sacred Stone art variants | Supplied references |
| CHK-02 | Physical checkpoint placement, contact and logical state | CHK-01, MOD-01 |
| CHK-03 | Dormant, active and used chanting-energy visuals | CHK-02 |
| SAVE-01 | Restore rescue and checkpoint metadata with gameplay saves | RES-01, CHK-02 |
| MOD-02 | Mod Options submenu and all three working checkboxes | MOD-01, RES-02, CHK-02, CHK-03; existing speech hints |

MOD-01, RES-01 and CHK-01 can proceed independently. UI and effects can use development fixtures while their dependencies are built. A feature is release-ready only when its SAVE-01 integration and relevant acceptance checks also pass.

Before editing shared files, agents should identify ownership of the options menu, configuration, save lifecycle and gameplay-event hooks. Extend existing systems rather than introducing parallel ones.

## 3. Shared behaviour contracts

### 3.1 Rescue scope and states

“Current area” means a **logical rescue chapter**, including its secret rooms. It is not necessarily one engine level, path or camera.

| State | Meaning | Artwork |
| --- | --- | --- |
| Saved | The game has confirmed this Mudokon’s rescue in the current timeline | Supplied yellow Mudokon face |
| Dead | This rescuable Mudokon has a confirmed death/loss outcome in the current timeline | Supplied Mudokon death/skull image |
| Remaining | A member of this area’s rescue population who is neither saved nor dead | Dark silhouette derived from the Mudokon face, visible against black |

For complete data, **saved + dead + remaining = the area’s total**.

Remaining includes undiscovered Mudokons and those in secret rooms. An unloaded, offscreen or temporarily absent actor is not automatically dead. Only members of the rescue objective belong in this roster; native helpers must not be added merely because they use a Mudokon class.

If the game applies an explicit loss outcome when leaving an area, follow the verified gameplay event. Do not invent deaths just because the player moves to another camera or path.

### 3.2 Checkpoint state

| State | Meaning | Visual |
| --- | --- | --- |
| Dormant | No recorded activation in the loaded timeline | Unlit object; no orbs |
| Active | The current automatic checkpoint | About three animated blue chanting orbs in/around the centre; slight light on the stone |
| Used | Previously activated, but superseded by another checkpoint | One very faint animated blue orb; barely perceptible illumination |

There is at most **one active automatic checkpoint** across the loaded playthrough, even if it is offscreen.

**Active checkpoint and active QuikSave are different concepts.** The current fork’s save system decides which snapshot death restores. A later manual QuikSave may supersede the checkpoint as the death-return state. Taking it does not move the shrine, create another shrine or extinguish the active checkpoint’s three orbs. Preserve the existing save precedence. [Q1]

### 3.3 State ownership

| Data | Lifetime |
| --- | --- |
| Three Mod Options preferences | Application configuration; independent of gameplay saves |
| Rescue outcomes and their area membership | Gameplay timeline; restored with the world |
| Active checkpoint identity and activation history | Gameplay timeline; restored with the world |
| Particle positions, fades and decorative animation phase | Cosmetic; may be reconstructed from logical checkpoint state |
| Fixed area totals, shrine positions and art assignments | Content/configuration associated with the supported game data |

Turning a display off does not stop its logical state being maintained. Loading a gameplay save does not revert the player’s current Mod Options preferences.

## 4. Story MOD-01 — Persist the three mod settings

**Player story:** As a player, I want my mod choices remembered so I can keep my preferred presentation between sessions.

**Deliverable:** Three independent Boolean preferences, integrated into the existing configuration system.

### Requirements

- Provide settings for **Sacred Stone Checkpoints**, **Speech Command Hints**, and **Mudokon Rescue Tracker**.
- Default missing settings to enabled, including when upgrading an older installation.
- Preserve explicit false values and unrelated configuration.
- Use the project’s existing naming and persistence conventions; the labels above are player-facing text, not required source-code identifiers.
- Keep preferences outside checkpoint, QuikSave and named-save gameplay state.
- Expose the same settings to the menu and feature code; avoid duplicate sources of truth.

### Acceptance criteria

- [ ] A configuration with no new keys produces three enabled settings.
- [ ] Each setting can be changed without changing the other two.
- [ ] Choices survive a normal process restart.
- [ ] Loading or restarting gameplay leaves the configured preferences intact.
- [ ] Existing sound, video and input preferences remain intact.

## 5. Story RES-01 — Track rescue progress by logical area

**Player story:** As a player, I want the tracker to represent everyone belonging to this area, including hidden Mudokons and outcomes from earlier rooms.

**Deliverable:** A queryable area-progress model, an explicit area-to-map mapping, and reliable rescue/death updates.

### Requirements

1. Inventory the supported original-game rescue population. Use the expected totals in Appendix A and reconcile them against the owner’s installed game data.
2. Distinguish **RuptureFarms — first visit** from **Zulag 1 — return**. Reused scenery or related engine identifiers do not make them the same rescue population.
3. Assign secret rooms to their parent rescue chapter. Group Stockyard Escape and the Free-fire Zone into the 12-rescue scope used in this specification.
4. Reuse existing authoritative per-area or per-Mudokon information if it is sufficient. Otherwise add the smallest reliable record of outcomes, keyed by stable map identity and visit/chapter where necessary.
5. Do not use runtime pointers, actor creation order, or a count of currently loaded actors as persistent identity.
6. Confirm rescue at the gameplay system’s successful rescue event. Confirm death at the corresponding final outcome event. Removing a rescued actor from the world must not subsequently count it as dead.
7. Make repeated notifications harmless: one roster member contributes to exactly one state at a time.
8. Preserve outcomes through camera changes and track events while the UI is hidden.
9. Keep this model observational: it must not modify the game’s rescue totals, endings, AI or death rules.

A global saved/dead counter is not automatically sufficient for per-area results. Prove any reconstruction from existing counters and flags before relying on it. No interactive per-Mudokon inspection or secret-location hints are required.

### Acceptance criteria

- [ ] A new first visit to RuptureFarms reports 28 remaining, 0 saved and 0 dead.
- [ ] A controlled example with 2 rescues and 1 death reports 2 saved, 1 dead and 25 remaining.
- [ ] Re-entering a camera or secret room does not reset or duplicate outcomes.
- [ ] An actor disappearing because of a rescue or camera unload is not counted as a death.
- [ ] Native helpers outside the rescue roster do not add tracker slots.
- [ ] The first and return RuptureFarms populations are independent.
- [ ] The supported roster reconciles to 99 unique rescuable Mudokons, with the area totals in Appendix A.
- [ ] Queries remain correct while the tracker checkbox is disabled.
- [ ] Save restoration passes SAVE-01 before the feature is considered complete.

## 6. Story RES-02 — Render the pause-menu rescue tracker

**Player story:** As a player, I want to pause and see how many Mudokons I have saved, lost and still have to rescue in this area.

**Deliverable:** A compact, non-interactive icon block inside the existing pause menu.

### Requirements

- Render exactly one icon for each member of the current logical area’s rescue population.
- Use the supplied yellow face for saved Mudokons and the supplied death/skull image for dead Mudokons. A generic system emoji is not a substitute.
- Derive the remaining-state silhouette from the Mudokon face. Use a dark charcoal fill and, if needed, a restrained edge treatment so it is distinguishable on black.
- Target an icon height of **approximately half the existing pause-menu font height**, measured in the same logical rendering scale. Preserve each image’s aspect ratio.
- Arrange compact rows in the default saved/dead/remaining order. The icons represent counts; their positions need not identify specific NPCs.
- Fit the largest supported area, 28 icons, without covering menu commands or requiring scrolling. The earlier generated four-by-seven arrangement was illustrative, not a requirement.
- Use the existing font, colour treatment and spacing conventions for a short area/Mudokon heading if needed.
- Display the current gameplay state when the pause menu opens. Apply restored state before rendering the tracker after a load.
- Omit the block in known zero-rescue areas and whenever the option is disabled.
- Handle incomplete legacy-save data through the explicit fallback in SAVE-01.

### Acceptance criteria

- [ ] Fresh RuptureFarms displays 28 distinguishable dark silhouettes.
- [ ] The 2-saved/1-dead example displays 2 yellow faces, 1 supplied death icon and 25 silhouettes.
- [ ] All three states remain recognisable at the intended small size.
- [ ] The block fits at the original gameplay/menu scale and at the owner’s supported display scaling.
- [ ] Menu navigation, selection highlights and existing pause commands remain unobstructed.
- [ ] Hiding and restoring the tracker does not change or lose its data.
- [ ] A restored save immediately displays its restored outcomes.

## 7. Story CHK-01 — Prepare the four Sacred Stone variants

**Player story:** As a player, I want checkpoints to look like recognisable objects Mudokons have built from the materials available around them.

**Deliverable:** Four game-usable variants based on the supplied Sacred Stone reference and the accepted portions of the concept sheet.

### Shared design

Use the original Sacred Stone as the base: a central suspended stone/relic, a supporting frame, and handmade bindings. Preserve a recognisable family silhouette across variants. Keep the object small enough to fit existing scenes and be legible at gameplay scale.

The checkpoints should feel assembled by Mudokons. The industrial version is an improvised sacred object made from factory waste.

| Variant | Environments | Material direction |
| --- | --- | --- |
| **Core Sacred Stone** | Monsaic Lines; natural areas without a more specific variant | Original reference’s stone, wood and bindings |
| **Industrial** | RuptureFarms, Zulags, Boardroom and appropriate industrial Stockyard locations | Salvaged metal, pipes, rubbish, bones, chains and improvised lashings |
| **Paramonia** | Paramonia and its temple/nest environments | Moss, vegetation, weathered stone, wood and vines |
| **Scrabania** | Scrabania and its temple/nest environments | Dust, dry bindings, eroded stone and sun-bleached local materials |

### Requirements

- Retain the approved industrial, Paramonia and Scrabania concepts as material/shape references.
- Discard the concept sheet’s separate Monsaic design. Do not create a fifth variant.
- Remove Mudokon face/skull emblems from all checkpoint art.
- Remove golden/amber emissive treatments. Natural rust, sand and brown material colours remain appropriate.
- Keep the base object unlit; add the blue energy through CHK-03.
- Prepare resources in the current engine’s supported format, with correct transparency, scale, anchor and depth handling.
- Keep the centre usable for the energy effect. Avoid excessive detail that disappears at the intended size.
- Record which source references were used. Missing reference access is an asset dependency, not permission to substitute unrelated art.

### Acceptance criteria

- [ ] Exactly four variants exist and are usable by the renderer.
- [ ] Monsaic uses the Core Sacred Stone.
- [ ] All variants remain recognisable as the same checkpoint family at gameplay scale.
- [ ] Industrial materials include the scavenged character described above.
- [ ] Paramonia reads as mossy; Scrabania reads as dusty and weathered.
- [ ] No checkpoint contains a Mudokon face/skull icon or golden emission.
- [ ] Representative in-game views show suitable scale, transparency and integration with the background.

## 8. Story CHK-02 — Place physical checkpoints and connect activation

**Player story:** As a player, I want to see a checkpoint before reaching it and activate it by touching the object.

**Deliverable:** World objects associated with the existing automatic checkpoints, plus authoritative active/used state.

### Requirements

1. Inspect the working fork’s checkpoint definitions, activation rules and save service. Build a placement mapping using actual stable checkpoint identities.
2. Preserve the existing checkpoint sequence, eligibility rules and intended traversal routes. Do not add extra save opportunities as part of this feature.
3. Place the appropriate variant at each checkpoint, grounded in the scene and aligned with Abe’s gameplay plane and scale.
4. In Sacred Stone mode, activation must visibly correspond to Abe contacting the object’s footprint. Merely drawing a shrine elsewhere inside a large invisible trigger is insufficient.
5. Audit unusual trigger shapes, entrances, camera edges, ledges and mounted traversal. Use explicit per-location placement or contact adjustments where needed. Record adjustments and preserve classic-mode behaviour.
6. Call the existing checkpoint service when eligible contact occurs. Preserve its saved position, recovery data and snapshot replacement rules.
7. Update the active identity and activation history only when checkpoint activation succeeds. The newly captured state must agree with the newly active checkpoint; do not capture the old identity and update only the live display.
8. Successful activation marks the new checkpoint active and a previously active checkpoint used. Re-touching the current checkpoint must not create repeated saves each frame. Reactivation of an older checkpoint follows the verified existing eligibility rules.
9. Keep the object passable. It must not block Abe, followers, enemies, projectiles or existing interactions.
10. Treat creating/reloading the visual object, resuming pause, or enabling the option as presentation events, not new checkpoint contacts.

### Classic-mode behaviour

When the Sacred Stone checkbox is off:

- Hide all shrine objects and their energy.
- Use the original green diamond/triangle checkpoint feedback and original activation behaviour.
- Continue recording logical checkpoint identity/history so re-enabling the feature shows the correct state.
- Do not create a checkpoint, clear a snapshot or change save precedence merely because the setting changed.

When enabled, suppress the original checkpoint diamond for these activations. Do not suppress unrelated QuikSave/QuikLoad feedback.

### Acceptance criteria

- [ ] The first representative shrine is visible before Abe reaches its activation footprint.
- [ ] Contact with an eligible shrine activates the existing checkpoint exactly once.
- [ ] Failed or ineligible activation does not falsely change checkpoint state.
- [ ] After successful activation of A and then B, B is active and A is used.
- [ ] Camera unload/reload does not duplicate objects or forget their logical state.
- [ ] Foreground/background placement, camera edges and relevant traversal modes work without new obstacles.
- [ ] With the option off, original checkpoint feedback and behaviour work.
- [ ] Re-enabling the option reveals the current state without another save.
- [ ] Every supported automatic checkpoint has an audited placement or a documented integration issue; unresolved placements are not reported as complete.

## 9. Story CHK-03 — Show checkpoint state with chanting orbs

**Player story:** As a player, I want to recognise an unused checkpoint, the current checkpoint and an older checkpoint from their spiritual energy.

**Deliverable:** A cosmetic state-driven effect shared by all four variants.

### Requirements

- Match the visual character of the blue orbs emitted by Abe and other Mudokons while chanting. Reuse suitable existing visual resources where possible.
- Anchor the effect in and around the **centre of the suspended stone**.
- Dormant: no orbs and no emitted light.
- Active: nominally three small animated orbs, with restrained motion around the centre.
- Used: nominally one much fainter animated orb, conveying that energy remains but the checkpoint is no longer current.
- Let the blue light illuminate the sacred stone only slightly. Avoid a bright halo, screen-wide lighting or a warm/golden core.
- Keep states recognisable against the representative backgrounds of all four environments.
- Derive appearance from CHK-02’s logical state. A short visual transition is fine, but gameplay pause/load must not leave an obsolete state displayed.
- Reuse the **appearance** of chanting without broadcasting gameplay chanting events. The effect must not cause possession, portals, enemy reactions, chant-droid attacks or power use.
- Use a cosmetic animation source that does not change gameplay randomness. Exact particle phase need not be serialized.
- Follow the engine’s pause, camera lifecycle and resource cleanup conventions. No new checkpoint sound or chant loop is required.

### Acceptance criteria

- [ ] Dormant, active and used objects show zero, roughly three and one faint orb respectively.
- [ ] Activation of B changes A from the active effect to the used effect.
- [ ] Blue light is subtle and confined to the stone’s immediate appearance.
- [ ] No golden glow or Mudokon emblem appears in any state.
- [ ] Nearby gameplay objects do not react as though Abe were chanting.
- [ ] Repeated camera changes and loads do not accumulate emitters or leave floating orphan effects.
- [ ] Disabling Sacred Stones removes both the objects and their effects.

## 10. Story SAVE-01 — Restore tracker and checkpoint state correctly

**Player story:** As a player, I want the new displays to describe the world I loaded, including when I undo a rescue, death or checkpoint visit.

**Deliverable:** Consistent integration with the current QuikSave, automatic checkpoint, death recovery, restart and named-save routes.

### Requirements

- Inspect the current implementation before choosing serialization hooks. The older plan describes intended QuikSave behaviour but does not verify the owner’s present code. [Q1]
- Capture or reliably reconstruct area rescue outcomes, active automatic checkpoint identity and previously activated checkpoints.
- Restore these with the gameplay world before rendering their UI/effects.
- Roll back future rescues, deaths and checkpoint visits when restoring an earlier timeline.
- Keep snapshot identity/history internally consistent with the checkpoint that created the snapshot.
- Retain state when visual features are disabled; keep player preferences outside snapshots.
- Preserve the current relationship among manual QuikSave, automatic checkpoint replacement, death recovery and Restart Path.
- Reconstruct particles from logical state; do not serialize cosmetic runtime pointers or require exact particle animation frames.
- Clear gameplay metadata for a genuinely new playthrough. A normal camera transition is not a new playthrough.

### Named-save and older-save compatibility

The supplied plan requires compatibility with original Oddysee named saves. Preserve that constraint unless the owner’s current implementation already establishes a different explicit contract. [Q1]

- Reuse the mod’s existing supported extension mechanism for added metadata. Keep the retail named-save binary format compatible.
- If a sidecar is necessary, bind it to the exact save contents/version so overwriting or copying a save cannot silently attach stale outcomes.
- For older saves without new metadata, reconstruct only information that the save and map state reliably establish.
- If the current checkpoint is known, mark it active. Unrecorded older checkpoint visits receive dormant presentation; do not invent a used history.
- If exact current-area rescue counts cannot be reconstructed, show the short fallback **“Rescue data unavailable for this save”** in place of the icon row while the tracker is enabled. Do not display guessed counts.
- Keep that fallback until the area state becomes fully knowable, such as entering a new, fully tracked rescue area. New saves preserve the completeness state as well as known outcomes.
- Document the actual fallback supported by the inspected save data. Missing cosmetic metadata must not prevent otherwise valid gameplay saves from loading.

### Acceptance criteria

- [ ] QuikSave, rescue or lose a Mudokon without crossing another checkpoint, then QuikLoad: the tracker returns to the captured result.
- [ ] Death restores metadata matching the snapshot the existing system actually selects.
- [ ] Restoring a retained earlier fixture restores its active checkpoint and used history, discarding later visits.
- [ ] A checkpoint-created snapshot restores that same checkpoint as active.
- [ ] Restart Path restores metadata appropriate to its existing restart baseline.
- [ ] New game clears prior progress/history while preserving preferences.
- [ ] Loading a save leaves the player’s current Mod Options settings unchanged.
- [ ] Legacy saves remain loadable and any incomplete data is handled honestly.
- [ ] Repeated restores do not duplicate Mudokons, shrine objects or effects.

**Test setup caution:** An automatic checkpoint may overwrite the single active QuikSave slot. A rollback-across-checkpoints test must use an explicitly retained fixture or another existing supported load route; do not assume an earlier QuikSave remains available after a later checkpoint. [Q1]

## 11. Story MOD-02 — Add Mod Options and connect the checkboxes

**Player story:** As a player, I want to enable or disable each presentation mod from the normal Options menu.

**Deliverable:** An accessible **Mod Options** submenu alongside the existing Sound, Video and Input categories.

### Menu contents

| Checkbox label | Checked | Unchecked |
| --- | --- | --- |
| **Sacred Stone Checkpoints** | Four environmental variants and their blue orb states | Original green checkpoint indicator and classic presentation |
| **Speech Command Hints** | Existing GameSpeak hint UI | Hint UI hidden |
| **Mudokon Rescue Tracker** | Pause-menu rescue tracker | Tracker hidden |

### Requirements

- Use actual checkboxes with clear checked/unchecked state and a separate navigation/focus highlight.
- Read and write MOD-01 settings.
- Follow existing menu font, spacing, input, back/cancel and navigation conventions.
- Support the keyboard/controller routes already supported by Options. Do not introduce a separate binding scheme.
- Apply the setting to the relevant view on exit/resume without requiring a game restart.
- For speech hints, gate the existing UI; preserve GameSpeak input, commands and NPC behaviour.
- Apply checkpoint toggling as defined in CHK-02, including ongoing state tracking.
- Apply tracker toggling as defined in RES-02, including ongoing outcome tracking.
- Keep the three settings independent. No master switch, QuikSave checkbox or general bug-fix switch is part of this story.
- If the existing options screen is reachable through multiple menu routes, ensure they share the same submenu/state rather than creating separate preferences.

### Acceptance criteria

- [ ] Options contains a navigable **Mod Options** entry beside its existing categories.
- [ ] The submenu contains exactly the three specified feature checkboxes.
- [ ] Checkbox values reflect saved preferences when opened.
- [ ] Keyboard/controller focus and back navigation follow the existing menu conventions.
- [ ] Each checkbox produces the specified visible result when returning to the relevant view.
- [ ] Hiding speech hints does not disable GameSpeak.
- [ ] Toggling does not reset rescue outcomes, checkpoint history or the QuikSave slot.
- [ ] All eight on/off combinations work without one feature changing another.
- [ ] Selected preferences persist after relaunch.

## 12. Integration and completion

Each story’s handoff should identify its implementation changes, any map or asset data added, and which acceptance criteria were exercised. State unresolved issues plainly. Do not claim runtime verification from source inspection alone.

Use focused verification for the changed behaviour:

| Area | Minimum integration coverage |
| --- | --- |
| Rescue display | Fresh 28-icon area; mixed saved/dead/remaining state; secret-room visit; first/return RuptureFarms distinction; zero-rescue area |
| Shrine presentation | One playable placement per variant; audited unusual checkpoint placements; A-to-B activation; classic-mode comparison |
| Save lifecycle | QuikLoad rollback; death; restart; retained earlier fixture; legacy save with missing metadata |
| Menu/configuration | All eight preference combinations; keyboard/controller navigation where supported; process restart |
| Resource lifecycle | Repeated pause, camera transitions and restore cycles without duplicate objects/effects |

Use existing test infrastructure or reproducible in-game fixtures where available. Runtime comparison is required for sprite readability, contact alignment and subtle lighting. Keep automated checks focused on state invariants and restore behaviour.

Completion means the three features work in the current modified game, the four art variants follow the corrected direction, preferences persist, and the new state follows the existing save lifecycle. Do not mark all work complete while known map placements, reference assets or restoration paths remain unresolved.

## Appendix A — Original-game rescue populations

The nonzero counts below are cross-checked against the original-game walkthroughs in [W1] and [W2]. They describe the 99-rescue campaign, not New ’n’ Tasty. They are expected content totals; engine IDs and individual roster membership still require verification against the owner’s game data.

| Logical area | Rescuable Mudokons |
| --- | ---: |
| RuptureFarms — first visit | 28 |
| Stockyard Escape, including Free-fire Zone | 12 |
| Monsaic Lines | 0 |
| Paramonia exterior | 0 |
| Paramonian Temple | 3 |
| Paramonian Nests | 0 |
| Scrabania exterior | 0 |
| Scrabanian Temple | 6 |
| Scrabanian Nests | 0 |
| Stockyard Return | 0 |
| Zulag 1 — return to RuptureFarms | 25 |
| Zulag 2 | 9 |
| Zulag 3 | 10 |
| Zulag 4 | 5 |
| Boardroom | 1 |
| **Total** | **99** |

[W1] separates Stockyard Escape’s 3 rescues from the Free-fire Zone’s 9; this spec groups them as 12. The nest finales are listed separately for area mapping and add no further rescue population to their respective temple totals. [W1][W2]

The count table is not a traversal script: Paramonia and Scrabania ordering must not be hard-coded from the order of these rows.

## Appendix B — Art reference manifest

Use the references together with the corrections in this document. The generated concept sheet is an early visual exploration; its written labels are not gameplay requirements.

| Reference | Supplied file | Intended use |
| --- | --- | --- |
| Saved Mudokon face | [4356.webp](https://chatgpt.com/library?file_id=libfile_fde3_f-8928e8b7ef5c8191aafd04012581b709_c83b99e6603c819196bdc256c0d5d31c&account_id=personal) | Yellow saved icon; shape source for the remaining silhouette |
| Mudokon death/skull | [4357.png](https://chatgpt.com/library?file_id=libfile_fde3_f-10b4de1538fc8191b2c9424f9917663b_c83b99e6603c819196bdc256c0d5d31c&account_id=personal) | Dead state in the pause-menu tracker |
| Sacred Stone | [4387.jpeg](https://chatgpt.com/library?file_id=libfile_fde3_f-15714049557c81919921a3dfc4faf261_c83b99e6603c819196bdc256c0d5d31c&account_id=personal) | Primary checkpoint shape and construction reference |
| Generated checkpoint concept sheet | image-0.png; conversation attachment ID: file_00000000ba54820b83984b8f6eaa6ca3 | Core/industrial/Paramonia/Scrabania family reference, with the corrections applied |

The reference links identify the supplied originals. Coding environments without access need those same files supplied as inputs. Reference images are not claimed to be finished engine sprites or embedded binary assets in this Markdown document.

## Appendix C — Evidence and companion material

**[Q1] Existing project document:** *Implementation plan for Exoddus-style QuikSave in Abe’s Oddysee*, uploaded as **oddworld-oddysee-quiksave-plan.md**, reviewed **26 November 2026**. Used for integration constraints concerning active snapshots, checkpoint replacement, restart data and original named-save compatibility. Its older “implementation pending” status is superseded by the owner’s statement that QuikSave/QuikLoad have been added. This handoff does not independently verify the current fork’s implementation.

**[W1] Original-game rescue counts:** Syonyx, [Abe’s Oddysee — Guide and Walkthrough, section 4: Mudokon & Secret Index](https://gamefaqs.gamespot.com/ps/198224-oddworld-abes-oddysee/faqs/28795). Last recorded revision **31 March 2006**; consulted **29 November 2026**.

**[W2] Independent rescue-count cross-check:** [The Walkthrough King — Oddworld: Abe’s Oddysee](https://www.walkthroughking.com/text/oddworld.aspx), area headings. The page shows a numeric update date whose day/month convention is unspecified; consulted **29 November 2026**.

**Design authority:** The owner’s discussion and subsequent corrections in this conversation. Statements about broader Oddworld mod history or later games are not dependencies of this implementation.
