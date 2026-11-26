---
name: branch-workflow
description: Branch roles and upstream sync for the R.E.L.I.V.E. fork.
metadata:
  version: "1.0"
  owner: "Jarryd Adaens"
  repo: "alive_reversing"
---

# Branch workflow

`upstream` is AliveTeam’s `AliveTeam/alive_reversing` repository. `origin` is
the `JarrydAdaens/alive_reversing` fork and the default push remote for this setup.
Check remote URLs and branch tracking with `git remote -v` and `git branch -vv`.

| Branch | Role |
| --- | --- |
| `master` | Mirrors `upstream/master`. Update it by fast-forward only and keep fork commits on `jarryd/` branches. |
| `jarryd/main` | Fork trunk. Promote verified work here from `jarryd/develop`. |
| `jarryd/develop` | Integration branch for topic work and upstream changes. |
| `jarryd/<topic>` | Start from `jarryd/develop` and integrate the finished change back into it. |

Check `git status --short --branch` before switching or merging. Coordinate with
the owner of any in-progress changes before using a shared worktree for branch work.

For a feature or fix, start a topic branch from the integration branch. For
example, `git switch -c jarryd/save-tests jarryd/develop` starts a branch for save tests.

## Bring in upstream changes

Fetch AliveTeam’s changes, fast-forward `master`, then merge into the integration
branch. Merge the fork trunk into the integration branch first to pick up any
commits already landed there. Run each command in order and stop on a failure.

```sh
git fetch upstream
git switch master
git merge --ff-only upstream/master
git switch jarryd/develop
git merge --no-edit jarryd/main
git merge --no-edit master
```

If the `master` update fails to fast-forward, inspect the divergence before
moving any refs. Resolve integration conflicts on `jarryd/develop` and run the
build and checks listed in [AGENTS.md](../AGENTS.md#commands-and-constraints).
After verification, promote the integrated changes to the fork trunk.

```sh
git switch jarryd/main
git merge --ff-only jarryd/develop
```

## Publish fork branches

When a push is authorized, send the `jarryd/` branch to `origin`. On the first
push, use `git push -u origin jarryd/main` or `git push -u origin jarryd/develop`
to set its tracking branch. The checked-in [CI workflow](../.github/workflows/ci.yml)
runs on pushes to `master` and pull requests targeting `master`. Use local
verification for the fork branches until CI is configured for them.
