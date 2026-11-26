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

The fork uses the tested upstream beta at `155ae1d2637f21ae4762b012f6585acb4b962a41`
as its base. This revision provides the Oddysee quick save and quick load used
in the [Milestone 1 playtest](implementation-plans/milestone-1/oddysee-quiksave/plan.md#evidence-and-execution-record).

| Branch | Role |
| --- | --- |
| `master` | Mirrors `upstream/master`. Update it by fast-forward only. |
| `jarryd/main` | Beta-based fork trunk. Promote verified work here from `jarryd/develop`. |
| `jarryd/develop` | Integration branch for topic work and updates from `upstream/beta`. |
| `jarryd/<topic>` | Start from `jarryd/develop` and integrate the finished change back into it. |
| `jarryd/pre-beta-main`, `jarryd/pre-beta-develop` | Archived master-based fork branches, including the baseline build history. |

Check `git status --short --branch` before switching or merging. Coordinate with
the owner of any in-progress changes before using a shared worktree for branch work.

For a feature or fix, start a topic branch from the integration branch. For
example, `git switch -c jarryd/save-tests jarryd/develop` starts a branch for save tests.

## Bring in upstream changes

Fetch AliveTeam’s changes and review the incoming beta commits. Integrate them
on `jarryd/develop`. Run each command in order and stop on a failure.

```sh
git fetch upstream
git switch jarryd/develop
git merge --ff-only jarryd/main
git log --oneline HEAD..upstream/beta
git merge --no-edit upstream/beta
```

Resolve integration conflicts on `jarryd/develop` and run the build and checks
listed in [AGENTS.md](../AGENTS.md#commands-and-constraints). Playtest Oddysee
quick save and quick load when an update touches gameplay or saves.
After verification, promote the integrated changes to the fork trunk.

```sh
git switch jarryd/main
git merge --ff-only jarryd/develop
```

## Publish fork branches

When a push is authorized, send the `jarryd/` branch to `origin`. On the first
push, use `git push -u origin jarryd/main` or `git push -u origin jarryd/develop`
to set its tracking branch. Use local verification for the fork branches until
CI is configured for them.
