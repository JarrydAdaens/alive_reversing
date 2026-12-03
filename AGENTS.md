---
name: agents
description: Project instructions and conditional context routing.
metadata:
  version: "4.0"
  agentic_rails_source_version: "4.0"
  owner: "Jarryd Adaens"
  repo: "alive_reversing"
---
<!-- Adapted from the Agentic Rails context starter for R.E.L.I.V.E. -->

# R.E.L.I.V.E. instructions

This fork of R.E.L.I.V.E. is for playing Oddworld: Abe's Oddysee with quick save and quick load.

The project owner is Jarryd Adaens. The selected profile is **core**, recorded with the framework baseline in `.agentic-rails.json`. Project decisions and product identity belong to this repository. The manifest records framework provenance; it does not authorize replacing project content or selecting tools on the owner's behalf.

## Commands and constraints

| Task | Command |
| --- | --- |
| Initialize submodules | `git submodule update --init --recursive` |
| Configure Windows x64 | `cmake -S . -B build -G "Visual Studio 17 2022" -A x64 "-DSDL3_DIR=$env:SDL3_DIR" "-DCMAKE_PREFIX_PATH=$env:RELIVE_QT_PREFIX" "-DPERL_EXECUTABLE=$env:RELIVE_PERL" '-DCMAKE_POLICY_VERSION_MINIMUM=3.5'` |
| Build the game and engine tests in Debug | `cmake --build build --config Debug --target relive relive_lib_tests` |
| Run the engine test suite | `ctest --test-dir build -C Debug -R '^relive_lib_tests$' --output-on-failure` |
| Check changes for whitespace errors | `git diff --check` |
| Launch Oddysee from the game-data directory | `.\relive.exe AO` |

- Keep original game data, personal saves, and credentials outside Git.
- Preserve the existing Oddysee save and checkpoint behavior and Exoddus quick save and quick load.

Use these commands for their documented purpose, from the project root unless stated otherwise. Inspect actual source and configuration before inventing build or test commands. If a needed command has not been adopted, identify that gap and select a check appropriate to the changed artifact. Installation presence alone does not prove a plugin, rule, or host adapter is active.

For the Windows configure command, set `SDL3_DIR` to the x64 SDL3 CMake config
directory, `RELIVE_QT_PREFIX` to the x64 Qt 5.15.2 SDK prefix, and `RELIVE_PERL`
to `perl.exe`. CMake configures the Qt editor, so the SDK needs Widgets, Network,
and LinguistTools even for the game target. CMake 4.x needs the policy minimum
for bundled GLEW. Before running CTest, add the directory containing the built
`SDL3.dll` to the current shell's `PATH`. See the project README for Linux
instructions.

Run the launcher from the local Oddysee game-data directory. Put relive.exe and
the matching SDL3.dll there or make them available from that working directory.
The launcher checks for s1.lvl and r1.lvl when selecting Oddysee. The first run
converts the game data into a local `relive_data` directory.

For runtime verification and save fixtures, run
`./Scripts/StagePlaytest.ps1 -Game AO` (or `-Game AE`). Launch the build or
fixture executable with the returned directory as its working directory. The
script stages stock assets in a fresh, Git-ignored directory under
`build/playtests`. Put retained test saves there too. Use the Steam game-data
directory as the working directory when launching for the player's own play.

## Context routing

Start with this file and the files directly involved in the request. Architecture changes lead to relevant sections of `context/design.md`; routine edits do not require a design read. For substantial work, read the relevant milestone and its linked implementation plan. An adopted harness module leads to that module's instructions when its documented trigger applies. Read release and product-version policy only when the change affects those decisions. Load reference documents and shared skills when their contents are needed to resolve the current work.

Read the [active milestone](context/milestones/milestone-1.md) for the quick save
and quick load story, its status, and the linked implementation plan. See the
[Agentic Rails guide](AGENTIC_RAILS_README.MD) for optional templates and references.

For a Milestone 2 campaign or changes to gameplay profile setup or save
isolation, use the [Oddysee gameplay verifier](harness/oddysee-gameplay/README.md).

The engine uses C++17, CMake, and SDL3. Add project process when the work or user calls for it.

Before choosing a branch for fork work, syncing upstream, or publishing a branch,
read the [branch workflow](context/branch-workflow.md).

## Working agreement

Investigate discoverable uncertainty in repository evidence before asking the user. State assumptions when they materially affect the result. Honor established user authorization and current scope. Resolve an ambiguous choice before dependent work only when the evidence cannot determine it. Make the smallest coherent change that fulfills the request; refactor when necessary for that outcome. Preserve unrelated modifications, project decisions, historical paths, and original evidence. Give each policy and tracked fact one authoritative home.

Validate external input at filesystem, network, process, and data boundaries. Keep credentials out of source, logs, context, and generated artifacts. Choose verification according to the affected artifact and concrete risk. New behavior and bug fixes need meaningful checks; documentation and configuration changes need checks that establish their actual contract. A required check that cannot run remains an explicit incomplete result.

Maintain the current plan when one exists, including acceptance evidence and the next step for interrupted work. Do not create duplicate status trackers. Report what changed, why, checks performed, and material limitations. Claim runtime or visible behavior only with matching evidence. Commit, push, publish, and deploy only within explicit user authorization; the selected profile never grants that authorization. Resume from durable repository state so another session can continue without the whole conversation.
