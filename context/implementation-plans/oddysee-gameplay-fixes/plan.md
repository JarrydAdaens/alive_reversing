# Oddysee gameplay fixes and controller improvements

Implemented and verified in the `jarryd/main` worktree, based on `743177cb2`. The owner requested each item in order, with evidence for each change.

## Delivery and acceptance

| Step | Outcome | Checks |
| --- | --- | --- |
| 1 | Time silent movie sections using a monotonic clock, following the audio while it plays. [Source](https://github.com/MrSapps/alive_reversing/commit/34bd862703e3751a1a6b5ee458ca587f1101c2ac) | Movie-clock tests and a cutscene startup, skip and return to play check with disposable stock data. |
| 2 | Restore correct Oddysee sequence loop starts and preserve requested background-scale effect volume. [Loop](https://github.com/MrSapps/alive_reversing/commit/11766f32ba27a54ae3f2483ec929443cf969836e) and [effect volume](https://github.com/MrSapps/alive_reversing/commit/ceeb4249ec43457324b8b3517de824de58547ee4) | Volume matrix, engine tests and a stock gameplay audio check. |
| 3 | Let gamepad players create distinct named saves or choose an existing save with explicit overwrite confirmation. Retain the keyboard naming flow and use the existing Load menu. [Controller slot picker reference](https://github.com/mlgthatsme/alive_reversing/commit/8995de17767ebdbfd9228f6e6935071b9afd1e80) | Save twice, cancel overwrite, confirm overwrite, load a legacy save, and exercise QuikSave and checkpoint separation. |
| 4 | Keep actor shadows in the portal clip and checkpoint indicators outside it. [Source](https://github.com/MrSapps/alive_reversing/commit/d8f22490c9b287a305dd3603fcfa221d5720b305) | Renderer or ordering-table check at both scales and an engine suite run. |
| 5 | Deliver [Story 15](../../milestones/milestone-1.md#story-15) with a persisted Oddysee rumble toggle and optional haptics startup. [Compatibility reference](https://github.com/mlgthatsme/alive_reversing/commit/599001bfcb1cbf9feab33d7464feb894564f60bc) | Verify persistence, motor commands when enabled and disabled, controller disconnect and startup without a gamepad. |

Use CTest for engine units and the project's disposable playtest directory for stock-data checks. Record hardware and gameplay checks separately from automated results.

## Execution record

- Step 1 built and passed the engine suite before audio was adopted. Movie-clock tests cover video with no audio and video that outlasts its audio. With disposable stock data, BARRELS finished naturally and controller confirm skipped BEGIN and returned to gameplay.
- Step 2 built and passed the engine suite independently. Four volume tests cover full and half scale with explicit and default volume. A deterministic SEQ test invokes the Oddysee MIDI parser twice and verifies that the loop resumes at the first event after its delay. Audio was not evaluated by ear.
- Step 3 built and passed the engine suite before the portal patch. The stock fixture created two distinct files, checked that the first confirmation made no write, canceled an overwrite byte-for-byte, and confirmed an overwrite of the selected save. Manual and death checkpoint slots survived. The named loader accepted and restored a retail-format fixture. The stock fixture uses a virtual SDL controller and scripted pad commands.
- Step 4 built and passed engine checks. The Windows SDL3 renderer produced full- and half-scale captures with the checkpoint indicator visible on each side of the portal line. The renderer suite recorded zero failures and one warning for empty frames retaining the previous framebuffer. The captures exercise indicator clipping rather than a full stock actor exiting a portal.
- Step 5 built and passed the engine suite. Preference tests round-tripped all 16 checkbox combinations. In stock Oddysee, an SDL virtual controller reported a nonzero pulse, a zero motor command at disable, no pulse while disabled, and a pulse after re-enable. The virtual controller disconnected and the game continued. Physical controller vibration was not tested.

The final engine CTest run passed 151 tests. The normal Debug executable was rebuilt after the fixture restored the exact Engine.cpp bytes. The Release build opened a responding Oddysee window with stock test data. Release SHA-256 is `315969232abf58fdaf9cce864de97e94b5640690a5126fd70446be439a4755ff`.

Local evidence is in `build/Testing/Temporary/LastTest.log`, `build/gameplay-portal-both-scales/`, `build/gameplay-release-smoke.txt`, and `build/playtests/ao-e01e6d79-fca2-4d5f-9fd6-aa098f15bd07/gameplay-save-and-movies.txt`. The disposable fixture is `build/milestone-1-outstanding/gameplay-save-and-movies.hpp`.
