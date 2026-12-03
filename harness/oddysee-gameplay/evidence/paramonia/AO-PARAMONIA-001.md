# AO-PARAMONIA-001 — timed mine slap terminates the game

Abe's crouching action selected the stock timed mine in Paramonia, but the slap animation demanded a UXB object. At contact the type check aborted gameplay. The animation now delivers the action to either valid object type through its normal interaction method.

The stock mine is at engine level 2018, path 1, camera 3, TLV `{010303F0-00000000-00000000-00000000}`. The fixture starts Abe at (2467, 798), binds him to the stock floor, and sends Down and Ctrl through the SDL queue and original keyboard binding table. To exercise keyboard mapping in a background window, the disposable fixture build relaxes only the keyboard-focus guard. Both test stages use the same game-data, converted-file and generated-save hashes with `all-mods` effective. The generated fixture is a test starting position, not a save from an uninterrupted playthrough.

| Observation | Before | After |
| --- | --- | --- |
| Slap animation | Began at game frame 19 with the mine present. | Began at game frame 19 and looked identical before contact. |
| Contact | Fatal type mismatch. The lookup expected 7145 (UXB) and received 7074 (TimedMine). | Timer armed by frame 26 with deadline 115. |
| Detonation and continuation | The supervisor retained the frame and fatal log before ending the failed process. | Explosion observed on step 115 at frame 116. Abe retreated to camera 2 and was alive at frame 127. |

The separate owner report remains blocked pending its location and steps. The observer retained that disposition, then exercised the independently located Paramonia case. Active timed-mine save and restore is a separate case for the save coverage story.

## Local evidence

| Artifact | Path or SHA-256 |
| --- | --- |
| Baseline source | `8681b6d4879301d549ec34dc7bf7098f6569cc66` |
| Baseline fixture executable | `5a9f321408e0ec30053896f9b82a2ece187ce71c471c5d4c90c01225acbe0610` |
| Candidate Abe source | `4d9104dddb4b55859144e9bfe8699b4a7336872d5f16b4b798deaed1a557abf4` |
| Candidate fixture executable | `985878466ff48bb48a2f95e26d245cea626a5fce40f64f98ba7851c2aea02755` |
| Clean candidate executable | `d69bac91b687c8bae6148b440bf00bb4ed1c0aa7f3a0f2fed18a67696db1d823` |
| Before | [Report, trace and framebuffer directory](../../runs/timed-mine-bdf2ed65585049b4b34aec497c4248e2/) · report `16a61686b60cb20234477ed1940c0ee72587cd639a7fe44233f602527093847e` |
| After | [Report, trace and framebuffer directory](../../runs/timed-mine-5c1dee5254744da3ba16e590838a55a3/) · report `11dcd206c423fcf8aab3f8189c73570ad1da68392beab18179bb60e0ee912171` |
| Matched frame just before contact | `b5dcba33f9a080f83290c864570468fa55b96c7fff514bc29582a88c492dee21` |

The baseline and candidate share the same setup and input through contact. The candidate holds Left longer after arming, a step the baseline never reached. The post-detonation capture shows the next camera. The trace records the explosion object at the mine's authored coordinates rather than inferring detonation from a frame in another camera. Original game assets, staged saves and raw captures are local.

The Windows Debug game target built successfully and `relive_lib_tests` passed (1/1 CTest entry). Fixture-only edits to the frame loop and input implementation were restored byte-for-byte. This run used the active build cache with separate immutable binaries and fresh runtime stages because the active drive had limited free space.
