---
name: versioning-policy
description: Version and build metadata sources used by R.E.L.I.V.E.
metadata:
  version: "1.1"
  agentic_rails_source_version: "1.1"
  owner: "Jarryd Adaens"
  repo: "alive_reversing"
---
<!-- Adapted from the Agentic Rails context starter for R.E.L.I.V.E. -->

# Versioning

The project version comes from [CMakeLists.txt](../CMakeLists.txt), which also
configures CPack. [CI](../.github/workflows/ci.yml) passes its run number as
BUILD_NUMBER. The [runtime build label](../Source/AliveLibCommon/Sys_common.hpp)
uses build and platform metadata.

Feature progress is tracked in the [active milestone](milestones/milestone-1.md).
Review the CMake and CI configuration when planning a release.
