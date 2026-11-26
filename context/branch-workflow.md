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
| `jarryd/main` | Active beta-based fork branch for development and playable builds. |
| `jarryd/pre-beta-main` | Archived master-based fork with the baseline build and playtest history. |

Check `git status --short --branch` before switching or merging. Coordinate with
the owner of any in-progress changes before using a shared worktree for branch work.

Make routine fixes on `jarryd/main`. Use a short-lived topic branch from
`jarryd/main` when a change needs isolation. Merge it back after verification
so the next playable build contains the full set of fixes.

## Bring in upstream changes

Fetch AliveTeam’s changes and review the incoming beta commits before merging.
Use the build and checks in [AGENTS.md](../AGENTS.md#commands-and-constraints),
including an Oddysee save and load playtest when an update touches gameplay or
saves.

```sh
git fetch upstream
git log --oneline jarryd/main..upstream/beta
```

## Publish fork branches

When a push is authorized, publish the playable branch to `origin`. Use
`git push -u origin jarryd/main` on the first push to set tracking. Use local
verification for the fork until CI is configured for it.
