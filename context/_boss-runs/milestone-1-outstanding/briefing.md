# Milestone 1 outstanding work

The [milestone](../../milestones/milestone-1.md) owns delivery status. The
2026-11-29 request authorizes delegated implementation, tests and proof for
Stories 1, 4 and 7–14, followed by local commits for verified work. Start at
8d674ec653b9496dc65aa6d83a7325250efbc14b on the playable beta-based fork.
Use one implementation worker at a time, with inherited model and effort.
The host does not expose the executed model identity. Review save lifecycle
and compatibility changes independently before their completion commit.

The initial index was empty. The GameSpeak hint source and local playtest
handover already had edits. The Story 9 reference images, reference index,
Story 9 plan and milestone dependency note were supplied before this run.
Preserve their content. Keep staged game data, save fixtures and diagnostic
captures outside Git, and use copies for tests that write saves.

Use the active worktree's documented Windows Debug targets and CTest suite.
Each worker reports the actual commands, fixture and observed outcomes for
their acceptance checks. A missing external fixture leaves its check open.
Record checked identity and completion receipts with the work.

## First dispatch

Story 7 (MOD-01) owns the AO mod preference model, its lifecycle wiring,
and focused settings tests. Reuse relive.ini and preserve existing negative
and positive values and unrelated settings sections. Its worker owns new
AO settings source and tests and minimal necessary resource or engine wiring
and CMake registration. Menu routes, GameSpeak rendering and save behavior
are outside this worker's edit scope. No worker commits.

The roster, art and other stories enter implementation through their
milestone dependencies. Story 1 must establish the final save dispatch
contract before Story 13 can close against it. The exact Exoddus map
and sequence reported for Story 4 remain an external fixture dependency
unless recovered.


## Preferences implementation and next dispatch

Worker mod_preferences implemented the preferences model across six source,
CMake and test files. GetOddyseeModPreferences and SaveOddyseeModPreferences
are the shared AO session API. Individual focus tests passed 6/6 and the Debug
engine suite passed 123 tests across 15 suites. The Debug relive.exe SHA-256
was 921DC2E5FA51D8F4FDE7A816F2A1A85ED5773DBFF9228F88DAE01CA9DC4AEFF1.
The connected menu playtest still needs to verify relaunch and gameplay loads.

Dispatch Story 8 (RES-01) to rescue_progress. It owns the rescue roster and
chapter mapping, AO rescue/death hooks, the explicit stock loss hook, and
focused tests. It exposes timeline state to save integration and a read-only
query to the pause menu. No overlap with live preferences work. No worker
commits. Preserve the existing counters and endings.

A read-only audit of the staged converted Steam paths found 99 original
eligible Mudokon records and 99 distinct TLV GUIDs. Monsaic's 11 sit-chant
actors are helpers. Return-path chapter groups reconcile to 25, 9, 10 and 5.
Stockyard path 6 camera 6 has the explicit original loss trigger for 28
RuptureFarms workers. The staged stock maps expose 97 ContinuePoint records.

The previous Exoddus instrumented build again passed 24 edited Brewery
QuikSave/QuikLoad cycles. Its quick and named lever restores returned
switch 14 offscreen as 0 and after Abe returned as 1, matching prior
evidence. The original custom-level crash issue still contains a screenshot
and has no comments or map attachment.


## Isolated gameplay fixture and Sacred Stone sources

Use the disposable data in build/milestone-1-outstanding/ao. It contains
copies of the 14 stock level files and the converted AO tree. The Debug
preferences build reached a responding Windows game window from this
directory and preserved its INI SHA-256. Reuse this fixture by agreement
during serial testing. Keep gameplay fixture files and captures out of Git.

Four original dormant asset sources are staged as core.png, industrial.png,
paramonia.png and scrabania.png in build/milestone-1-outstanding/sacred-stone-art.
The built-in imagegen tool generated each separately. Verified the copies
against the source SHA-256 and verified an RGBA channel with fully transparent
and fully opaque pixels. Runtime import and actual rendering remain.

Shared generation prompt:

> Use case: stylized-concept. Make one production game sprite, an original walk-through checkpoint prop for a late-1990s-style 2.5D cinematic platformer. A low hand-built two-post frame suspends a single large open-centred, asymmetrically shaped stone relic from the top. Strong readable silhouette at a 90 px game height. Slight three-quarter depth while kept broadly front-facing for side-scrolling camera use. The entire prop with both feet fits comfortably in frame; no ground pad, no external shadows, true transparent background including see-through centre opening. Compact upright shape, suspension opening centred horizontally and about two-thirds from the bottom. Believable pre-rendered game miniature with subtly textured matte materials, restrained neutral cool lighting and quiet highlights. Sympathetic handmade details, low visual noise. Dormant sculpture only. No lights, no glow, no characters, no letters, no emblem, no skull, no face or eyes, no icons, no environment. Design novel details and silhouette from this description.

Variant material prompts:

- Core. Crooked dark hardwood uprights lashed to an asymmetrical forked crossbeam, woven brown cords and one small weight. The large suspended relic is rough grey basalt with a fractured open centre and a few abstract chisel cuts.
- Industrial. Salvaged dark iron pipes of uneven diameter with riveted steel collars and tied steel wire. A short slack chain holds a grey stone relic repaired with two bolted steel plates around its rim. Worn steel, grease and subdued rust.
- Paramonia. Uneven weathered pillar fragments and twisted dark wood with moss and sparse hanging vines. The suspended green-grey stone relic has a cleft open centre and vine-lashed rim. Quiet olive and stone grey.
- Scrabania. Sun-bleached bent wood posts, dry leather bindings and a few chipped fragments of sandstone attached by cord. The eroded sandy stone relic is suspended from a pale wood bracket. Desaturated tan and ochre stone, with cool seams.

The Exoddus baseline drill retry captured death at frame 56, but produced no
final health/restore assertion. A fresh fixture must change the setup rather
than repeat that same drill run.


## Sacred Stone asset dispatch

Next eligible worker, sacred_stone_assets, owns the four engine-imported
dormant assets, their variant/anchor API, build packaging and focused tests.
It may add a dedicated AO asset source or use the existing animation resource
loader. Use the four staged originals. Preserve transparency, verify absence
of emissive treatments and do a small-scale in-game asset preview where
feasible. No checkpoint contact, save, menu, orb behavior or worker commits.
Restore temporary test source bytes and rebuild the normal executable.

A disposable fixture builder at build/milestone-1-outstanding/build-fixture.py
can compile a header in the ignored build tree against the actual engine loop.
The fixture provides bool MilestoneFixture(BaseMap&) and
void MilestoneFixtureModal(BaseMap&). It keeps an exact Engine.cpp backup,
writes a separately named fixture exe, and restores the normal engine source.
Rebuild production after using it. No fixture currently owns Engine.cpp.


## Rescue model evidence

Worker rescue_progress delivered the roster, lifecycle hooks and focused
tests. AO Map owns GetRescueProgress. Its Query returns saved, dead,
remaining and completeness for the current logical area. GetSnapshot,
RestoreSnapshot, Reset and MarkAreaIncomplete are available for SAVE-01.

The production engine and tests built successfully after restoring the
temporary fixture instrumentation. CTest ran 127 gtests successfully. The
opt-in stock conversion test and all four focused model tests passed.
The gameplay fixture used stock R1P15C01 and the R1P20C06 secret and confirmed
0/0/28, two rescue completions and a fatal pit for 2/1/25, unchanged counts
after unload/revisit, first RuptureFarms bulk loss for 2/26/0, 12 unaffected
Stockyard workers, and 25 separate Zulag 1 workers. The disabled preference
case reached gameplay as false/true/false. The scenario exited 0.

Evidence in build/milestone-1-outstanding/rescue-progress-fixture. Runtime
trace SHA-256 40C8AA416BF3DEA15E368F7F9A84E5C2542F6CF19E8AF05D2F9D500BF65DFF77.
Production Debug relive.exe SHA-256
81547C5F8EFA36E4DDB3A213247B4C476B93C7DA62DF6E3EC4A8DA43AEADF861.
Save restore and gameplay-load preference preservation remain integration
acceptance in Story 13 and the Mod Options playtest.


## Additional fixture inputs

The two original ImageGen rescue icons are staged as saved.png and dead.png in
build/milestone-1-outstanding/rescue-icons-art. Sources are fully transparent
RGBA cutouts, independently checked by SHA-256. Preserve the user-supplied
rough icon files in the reference archive. The compiled UI icons should fit
the pause page and use the saved face silhouette for remaining Mudokons.

Prompt direction was a new simple transparent game UI pictogram legible
at 12 logical pixels, with a bold outline and flat fill. The saved face has
a high-domed yellow cranium, dark droplet eyes and a stitched smile. The
dead icon has a bone-white dome, black sockets, a notched jaw and small side
bones. The second generation pass removed added hard hats and kept the
simple face/skull and clean transparent background.

The retail save test uses build/milestone-1-outstanding/retail-ao. All 126
copied original files were checked against installed bytes. The isolated
AbeWin.exe SHA-256 is A431FCE584CA31DE19BE3C48B04777393A3034237D288CD48B49A5667F2100B5.
It presented a Steam Error while Steam was closed. User was asked to open
Steam for the retail client proof. The mod's separate fixture works.

In the stock AO collision audit, 91 of 97 ContinuePoint centres are within
30 world units of the nearest floor/rail elevation at their trigger bottom.
Six warrant closer geometry review. Scrabania path 7 camera 14 zone 31
shares the zone with camera 13 and has a 191-unit gap to the nearest track
at its centre x. Verify this authored duplicate before altering contact.


## Save parity dispatch

After Sacred Stone asset work releases the build, quiksave_parity owns
Story 1. It starts with the current working AO pause-menu and F5/F6
implementation. Make the manual/automatic/death ordering match the
accepted Exoddus parity where the existing Story 1 calls for it. Implement
Restart Path against the separate restart baseline and retain the
checkpoint-only fallback. Preserve the verified retail-like paused
confirm and Elum behavior. Changes to shared AE behavior require
regression evidence and are outside the routine AO implementation scope.

The worker owns AO QuikSave, Abe/Map dispatch and PauseMenu save/restart
integration, and the needed AO named-save format layers. Existing
NamedSaveWorld JSON remains loadable. Use staged original-data fixtures
for runtime and save-format round trips. For stock format references, use
the archived pre-beta SaveGame::Hash and Map::SaveBlyData/RestoreBlyData
implementations. The current AOData holds the 8192-byte binary structure,
and converted pinned-map GUIDs include original offsets. Record exact
format compatibility and launch evidence. Preserve others' edits and
restore transient fixture hooks before building production. No worker commits.


## Sacred Stone asset evidence

Worker sacred_stone_assets embedded the four 88-pixel-high dormant
sprites under assets/sacred-stone. They load with no loose asset files
and support the engine's normal mod path override. Story 11 consumes
InitSacredStoneAnimation, GetSacredStoneArt and SacredStoneVariantForLevel.
Frame and centre coordinates are in world units at full scale and use a
ground anchor. The initialization helper handles tint, layer and scale.

The final normal Windows Debug relive and relive_lib_tests targets built.
All three focused art tests and CTest passed. The SDL3 preview captured
industrial at RuptureFarms P15C1, Core at Monsaic P2C1, Paramonia at P1C1
and Scrabania at P2C1, paired with the background-only capture. All four
sprites rendered over 3,000 changed footprint pixels with an unchanged
transparent centre. Engine.cpp matched the pre-fixture bytes. Final
capture evidence is in build/milestone-1-outstanding/sacred-stone-art/colour-preview.
Trace SHA-256 72923778CDAA5849585037A716D98F42E406294EDC2B0984137157FCBD64FE95.
Full checkpoint placements and contact are Story 11.


## Save parity evidence and checkpoint worker

Worker quiksave_parity implemented and tested the AO snapshot ordering.
Eligible ContinuePoints replace the manual active slot. F6 uses a manual
snapshot when present and falls back to the checkpoint otherwise. A death
with a manual snapshot restores it after the fade. Restart Path restores
the separate checkpoint and discards the trapped manual save.

The stock RuptureFarms scenario verified mid-hop F5/F6 and normal death
restore, precise Abe motion, object identity, switch and rescue counter,
a later checkpoint overwriting the active slot, Restart Path, F6 to the
automatic state, and F5 deferred while teleporting. The four Elum cases
passed. Runtime trace build/milestone-1-outstanding/ao/story1-parity-runtime.txt
SHA-256 0403A02B8CDFE785F361730D1F1DCEF84ECA78B0007D6195D1AD30C194F0794C.
The normal Debug game and engine tests built after exact fixture restore.
CTest 1/1 passed. Production Debug SHA-256
3FB9DE74BE45E8EF688F33D40FD2EA49DBD4EF0DFCE869322B91C2A71D049518.
Retail named-save binary work remains part of Story 1.

Dispatch Stories 11 and 12 together to sacred_stone_world. This worker
owns AO Map and Abe checkpoint contact/presentation edits, new AO placement
and animation state sources, their tests and CMake registration. Reuse the
asset, preference and save APIs, preserve confirmed respawn routing, and
provide state capture/restore for the later timeline worker. Keep the
normal classic indicator and contact rules with the option off. Implement
blue cosmetic effects using the existing chant visual resource without
Chant gameplay events. No workers commit.


## Exoddus death retry

The current-source Exoddus fixture changed the drill to a normal DeathDrop
collision. The initial synthetic TLV lacked its end-of-list flag. The dump
located that test setup fault in Path::TLV_Get_At. With a correctly terminated
fixture, the stock callback advanced to Abe motion 56 and observed zero
health in Brewery P2C15. The engine window remained responsive, but the
runner produced no healthy-camera restore assertion in its deadline.
Trace build/story-4-exoddus/milestone-1-outstanding-pit-terminated-story4-death.txt.
The fixture executable SHA-256 is
02C33C4DB384AB90D15F3605C17CE9599CB7A966F2DEA80DB704B5A25747E301.
This does not settle the native Exoddus death/lever outcome. The screenshot-only
custom-map report also remains untestable as an exact case.


## Save timeline and retail adapter dispatch

After the checkpoint worker restores the production build, reuse
quiksave_parity for the shared save slice. It owns Story 13 and the remaining
Story 1 named-save adapter work in AO QuikSave, SaveGame, Map, the AO Load list
and AO converters, plus focused tests. It may extend the checkpoint and
rescue APIs only where required. It owns no Mod Options, pause tracker
rendering or unrelated game behavior.

The named JSON timeline value is optional and versioned. Keep older JSON
and stock retail .sav loadable. Legacy count fallback carries explicit
incompleteness. A reliably known stock checkpoint may become active,
with no inferred used visits. Apply the selected metadata before camera
objects render and before a named-load fallback checkpoint is reseeded.
Keep the AO preferences out of every gameplay snapshot.

Verify timeline rewind by manual F5/F6, the actual death route, automatic
checkpoint, Restart Path, full named and older fixtures, and genuinely new
game. Exercise terminal save data capture at the current checkpoint and
retained earlier fixture after a later visit. The original retail executable
verification is reported separately if the signed-in Steam client stays
unavailable. No workers commit. Review the save slice once before final
completion.


## Checkpoint and orb evidence

Worker sacred_stone_world implemented physical placement, Abe contact,
classic display, tracked checkpoint identity and cosmetic orbs. AO Map
publishes GetSacredStoneCheckpointHistory for SAVE-01. A confirmed
activation updates the history before the original two checkpoint captures.

The stock inventory audited all 97 ContinuePoint records and placed 96
distinct reachable IDs. The off-camera Scrabania P7 C14 zone 31 record
has a reachable same-zone C13 partner and no reachable floor through its
own rect. The classic trigger is preserved. Stacked reachable crossings
get the matching art/footprint on each plane. Two Stockyard factory
placements use Industrial. Eight outdoor placements use Core.

The five focused test cases passed. The full Windows Debug game and engine
tests built after exact fixture source restoration, and CTest 1/1 passed.
Playtest covered all four variants and active/used/dormant, classic green
feedback, genuine contact after toggle, actual Chant vs cosmetic effects,
mounted capture, death and resumed riding. SDL3 pixel measurements showed
active blue excess 158–173 and used excess 43–47. Evidence in
build/milestone-1-outstanding/story11-12-fixture. Runtime trace SHA-256
F7906296E1B8A0294D90BC826CFBCA46551E39CD9485B9D81C5537BD823C5679.
Mounted trace SHA-256 03C5C78C7ADF602AFDBFCE030612C5A49163E04760A7FC381ED72E76A9011A9B.
Production Debug SHA-256 EB0A52C7FFCF5F7FF9462CFA891DE6C02B6A16104F4C81A1D92745F3CC1C4F0A.
Pause/resume and timeline rollback remain integration checks.


## Tracker and options UI dispatch

After the save timeline worker releases the build, reuse mod_preferences
for Stories 9 and 14 and the remaining Story 7 integration checks. It owns
AO PauseMenu rendering and MainMenu Mod Options routes, new AO presentation
helpers and icon assets, Engine hint gating, and focused tests/CMake.
Preserve the new Restart Path action and named-load behaviour. Avoid the
owner's pre-existing local GameSpeakHints.cpp edit by gating at the
existing Engine render/reset boundary. No worker commits.

Use the two staged transparent icon originals and existing art embedding
pattern. Render a charcoal silhouette from the saved icon shape. Fit the
28-icon case alongside existing pause features and show a clear incomplete
legacy message. Open Mod Options through the title Options route, with
actual focus feedback and independently saved toggles. Wire current
visibility to the same preferences without resetting timeline objects,
manual slot or known choices.

Verify actual keyboard and controller navigation, eight combinations,
process relaunch, game/legacy load preserving the INI state, a new game,
the 28-icon and 2/1/25 cases, zero-rescue omission, legacy message and
active/used orb rendering on pause/resume. Record exact observed proof
including scale or route limitations and rebuild normal production.


## Save timeline evidence and review assignment

The worker passed native JSON rewind, absent/malformed/newer metadata
fallback, F6 and pause QuikLoad, A/B checkpoint history, normal death,
Restart Path and new-game preferences. The three focused serialization
tests and full configured engine suite passed. The production Debug game
built after instrument removal. Staged trace is
build/milestone-1-outstanding/ao/story13-runtime.txt with SHA-256
56EA52F7CDE206C8058B4380382817488DC532B64F70ADEFA2CD8E3531AB343E.
Normal Debug executable SHA-256
7CF30B2A24C3343CFD1D72A8C63CB4F3639B14DC3F8E0716911AD780A0AAF402.

Dispatch read-only review of Story 13 snapshot and named-load code and tests.
The checked file identity for this scoped review is 045b8726a8a7f61b55105e5a9533615a582917f4ab7c205a34cbda6ef789f6bb.
Review manual/checkpoint ownership, sequencing, compatibility and incomplete
state, and validate the claimed tests against the implemented path.
The UI implementation worker has disjoint ownership. No reviewer edits,
builds, commits, or updates to the story tracker.


### Independent save review finding

The scoped review found that named checkpoint capture can snapshot a
terminal rescue/death ledger entry while the Mudokon actor still owns a
Created TLV. The generic normalization treats that flag as spawnable.
After named load the tracker can show Dead or Saved while the worker
respawns. A pending death can also leave the written campaign counter
behind because the original increment occurs at destruction.

Before closing save acceptance, normalize named checkpoint snapshots
for confirmed outcomes and verify a genuine in-flight death or portal
completion followed by capture and named reload. Verify absent worker,
matching outcomes, correct counters, and unrelated TLV behavior. Fix the
same invariant in any later retail adapter based on these snapshots.
No release waiver.


## Final AO save work assignment

After the UI worker finishes, quiksave_parity owns the independent review
fix in trusted named capture and the remaining Story 1 retail-format
adapter. Preserve the UI worker's MainMenu Mod Options changes and
legacy tracker copy. Own named capture and the minimal Mudokon outcome
accessor needed to account for a still-alive dying actor. Existing save
JSON remains readable. Retail import/export is checked using the stock
8192-byte layout, checksum, original level/path mapping and authored TLV
ordering. Scope any export to known stock maps. Keep timeline metadata in
native JSON and keep retail bytes retail-compatible.

The production GameSpeakHints.cpp remains the owner's earlier change.
Unrelated local edits and the external Steam installation stay outside the
completion commit. No worker commits. Freeze the fixed save implementation
and rerun a scoped independent review before commit.


## Owner’s pushed bug fixes

The owner reports playtest bug fixes were pushed from another computer.
After local implementation and proof, fetch the active fork branch, inspect
the incoming changes and merge them with the verified local work. Resolve
conflicts by preserving both the owner’s fixes and adopted milestone
behavior. Keep the local pre-existing GameSpeak edit and handover recoverable
if they overlap. Rebuild and retest the integrated result before reporting.
This instruction authorizes fetch and local integration.


## Tracker, options and preference integration evidence

Worker mod_preferences delivered Stories 7, 9 and 14 integration. The two
new transparent icons are embedded and the remaining-state silhouette
uses the same saved-face shape. The pause command rows reserve space for
Restart Path, the camera label and the legacy message.

Normal Debug relive and relive_lib_tests built after exact fixture source
restore. CTest 1/1 passed with 139 gtests. All eight focused preference/art
tests and scoped whitespace checks passed. The test used real keyboard
navigation and input from a virtual Xbox-style controller. It exercised all
eight checkbox patterns, a fresh process reading saved preferences, new
game and named/QuikLoad, re-opening Mod Options with preferences preserved,
the fresh 28 and mixed 2/1/25 tracker, zero-rescue omission, the legacy
message, tracker visibility, and separate first/return rosters. It also
exercised active/used timeline rollback and Abe and Slig commands with
hints hidden, with real Chant preserved.

Visual proof and traces are in build/milestone-1-outstanding/story9-14-play.
The fresh tracker rendered at 640x240 and 960x720. Pixel checks verified all
eight checkbox patterns, 28 icons at both scales, 2 yellow/1 white/25
charcoal icons, and visible legacy text without a tracker panel.
Keyboard log SHA-256 0ECB2A5CF5B43B7F25FB77E5A0FE8139D35DA93C2BDFDC272F3B03738CDD7CEF.
Controller log SHA-256 7F90593A872F2C67F990A09967B5C97718C1FAE9115A02C04A70BE5B51741A08.
Visual proof SHA-256 8C56518F0DA10ED2D106AE52E65393FC9236D104D4B69B5E7826648A9E04DA68.
Normal Debug SHA-256 5D45BC84A54A2767138F06D13AC474AE8BC6B10BC74B508F05A19F4BD65EB66C.


## Final save evidence and independent recheck

The named-capture correction passed with a real portal completion and
fatal pit while both terminal TLVs were still Created. Two loads observed
the same survivor, both terminal workers absent, an unrelated switch
restored, classic saved/killed counters 1/1 and tracker counts 1/1/26.
Edited optional JSON changed only the cosmetic timeline. Normal Debug
relive and relive_lib_tests rebuilt; CTest 1/1 and scoped diff check passed.
Final local Debug SHA-256
9CA0456E515112753C41852948016FC8AA8C6FC39C66050286B2B30EE6C78DF5.

Retail format replay and independent byte-level verification checked the
8192-byte binary, the original 1919-word sum, all 709 R1 state pairs
including 65 retired slots, counter and switch restore, malformed input,
same-time JSON, failed native and optional export writes, and imported
binary re-export byte identity. Exact stock layout is validated before
native export. Inherited named-mount reconstruction and the original
Steam executable leg remain open. See the save traces in
build/milestone-1-outstanding/ao and independent report beside them.
Terminal trace SHA-256 8627F87973BB4AA48A05868F0FEF81E8AC2296F1D220B16CE15CE6DCDB415533.
Retail trace SHA-256 45A9353FAF1C9C652754223E0D4FA30C82B4BF42E3B770149ECBC090E1F83A01.
Independent byte-check SHA-256 0A40FF95A3D3146E3A75EFC73EEB93724BC4D25ABBCEBDB79ACD561C7F0D0889.

Recheck the named fix, stock file adapter, and remaining boundaries without
editing. Scoped review identity 2918843cbf2aed8f2ce9f967ab8a58b63bcce32e6089bbece613dbccae255de9.


The final independent save recheck passed the named terminal fix and
stock Load → Save As follow-up. An equal-time stock pair loaded JSON.
Immediate Save As produced a byte-identical stock binary and standalone
binary replay restored camera, actors, counters and switch. An edited
roster and an identical roster supplied through an explicit mod remained
JSON-only. The normal Debug game and test targets built and CTest passed.
Stock replay SHA-256 3628D60C548D6946117DF911458B1E4357C87B882EF77C42F9803406DAABAF8B.
Explicit mod replay SHA-256 9FBEDFE4858E4375C89905A1C68EE8DF75501459F5601BD9B84F37977A6D2F32.
Final local Debug SHA-256 0356AC3B12DD1A33C7AEF8C951E88992323293A7A34066F73E1081EEDCED168C.


## Integrated owner playtest fixes

Merged origin/jarryd/main at 7019b7f13, including the launch-game skill
at 00bd2a762 and the express-well movie fix. The AO Abe and test CMake
changes merged automatically. The local GameSpeak edit and untracked
handover remain recoverable as local changes.

Integrated Debug game and engine tests built. All 140 enabled GoogleTest
cases passed. The WellMovieConversion test passed separately, and the
99-Mudokon and 97-ContinuePoint audits passed against regenerated data.
Release relive.exe built, opened a responding Oddysee window, and
regenerated path version 21. In converted Monsaic P6C5 the switch-on
Scrabania route's initial film is SCRAB.DDV. The integrated stock Save As
gameplay replay passed with original camera, actors, counters and switch,
including retail-formatted save reload and byte-identical export. The
normal Debug game was rebuilt after restoring the fixture source.

Release relive.exe SHA-256 441F238A39E0615FBAD06BF0A421261A623C4246736C81F751889CD74D1BD128.
Release SDL3.dll SHA-256 9FA7BCB4C3667BFE4CF5E5B740A1DA708151AF0D499C2D0AFEE50C9874BA181C.
Normal Debug relive.exe SHA-256 9B37C5E522F8A77F060B960C6CE2D03F8F78B6A66E77249F32A801AED66163FC.
Integrated Save As runtime trace SHA-256 3628D60C548D6946117DF911458B1E4357C87B882EF77C42F9803406DAABAF8B.
Logs and disposable game data are under build/milestone-1-outstanding.


## Remaining local Story 1 acceptance

After the integrated build, quiksave_parity owns the remaining named
Elum reconstruction gap. Limit changes to AO named-save capture/restore
and Elum state or camera lifecycle code needed to retain the original
named checkpoint contract. Verify a mounted stock named checkpoint through
native JSON and the stock binary adapter, with exactly one Elum, mounted
controller identity and successful movement after load. Verify an on-foot
checkpoint and a save with no Elum. Preserve the express-well merge,
terminal-actor rule, stock save digest and existing Elum regression checks.
No worker commits. The actual original Steam executable remains pending
if the session is unavailable.


## Final named Elum build and proof

Warm stock Paramonia replay restored one Elum and mounted movement through
JSON and standalone stock PC .sav. The on-foot and no-Elum cases passed.
A fresh R.E.L.I.V.E. process loaded the mounted .sav, restored one Elum,
and accepted mounted movement. All four previous in-memory recovery
replays passed. Independent review passed named reconstruction and
recovery seeding. Both production configurations built, and the final
Debug engine suite passed 140 tests plus the two stock-data audits.
The normal Release window responded on staged v21 stock data.

Warm trace SHA-256 65E210065457F72C0C43E0CB03AF59602ADD4C29DABB963407FD0DBF58E7F82E.
Fresh trace SHA-256 C6F38AE29338AB745DE1C5D6F57E1760716973CA7AFCC8C9DC1ADCED6B269770.
Final Release SHA-256 F4C2B6057CF0E28728A21791BD63FB9A10B0E104838DA87EA4362CBC57048C58.
Story 4 final diagnostic reached a movie modal after Abe died and camera
changed, with no healthy restore observed. Heartbeat SHA-256
9F2C71E0C8A162139CE42CBD5D3BF3D17DB86D80304769CE135442A90AA1BFE0.
