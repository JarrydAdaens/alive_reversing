# Implementation plan — Persist Oddysee mod preferences

[Milestone 1, Story 7 (MOD-01)](../../../milestones/milestone-1.md#story-7) owns delivery status.

## Objective

Store three independent preferences for Sacred Stone Checkpoints, Speech Command Hints and Mudokon Rescue Tracker. Missing keys default to enabled. The menu and features read the same live values. Preferences survive relaunch and are independent of the loaded gameplay timeline.

## Current implementation

The fork uses `relive.ini` through [ResourceManagerWrapper](../../../../Source/relive_lib/ResourceManagerWrapper.cpp) and [IniFile](../../../../Source/relive_lib/IniFile.hpp). [DisplaySettings](../../../../Source/relive_lib/DisplaySettings.cpp) and [input settings](../../../../Source/AliveLibAE/Input.cpp) show the read-modify-write pattern. [Engine](../../../../Source/relive_lib/Engine.cpp) owns the current GameSpeak hint renderer. New preference handling applies to AO.

## Implementation

1. Choose an AO-specific settings section and load its three booleans with the existing INI conventions. Preserve explicit false values and fall back to the individual defaults when keys are absent.
2. Give the active AO engine session one preference owner accessible to menu and feature code. Keep it alive across gameplay load and reset. Document the interface for [RES-02](../rescue-tracker-pause-menu/plan.md), [CHK-02](../sacred-stone-checkpoints/plan.md) and [MOD-02](../mod-options-menu/plan.md).
3. Merge the three keys into the latest INI on a normal preference write. Follow the existing persistence/error conventions and preserve other sections and values. Exercise writes in both orders with existing input and display settings.

## Acceptance and verification

- An older INI with no new keys enables all three. All eight combinations round-trip, including explicit false values, without affecting video, sound, input or unrelated keys.
- Changing any preference affects only its own value. Restart the process with staged data to prove persistence. Load a named save, QuikLoad and begin a new game to prove settings survive timeline changes.
- Add focused coverage alongside [DisplaySettingsTests](../../../../Source/relive_lib/tests/DisplaySettingsTests.cpp) for missing keys and merge preservation. Use the active branch’s [Windows engine checks](../../../../AGENTS.md#commands-and-constraints).

## Continuity

Ready for engine work. Confirm the AO settings owner and INI write convention first. Record the changed sections, restart evidence and any remaining error cases here.
