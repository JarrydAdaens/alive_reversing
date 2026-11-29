---
name: launch-game
description: Launch the existing Windows build of Abe's Oddysee from this R.E.L.I.V.E. checkout. Use for /launch-game or a request to open or relaunch Oddysee.
---

Launch the x64 Debug build using the installed Steam game data. If this checkout already has a running Oddysee instance, report that it is open and avoid starting a duplicate. If the executable or game data is missing, report the missing prerequisite. The skill only launches an existing build.

From the repository root, use PowerShell. Use desktop execution approval if the sandbox cannot launch into the Steam folder.

```powershell
$ErrorActionPreference = 'Stop'
$engine = (Resolve-Path -LiteralPath 'build/Source/relive/Debug/relive.exe').Path
$gameDir = 'C:\Program Files (x86)\Steam\steamapps\common\Oddworld Abes Oddysee'
foreach ($levelFile in 's1.lvl', 'r1.lvl') {
    if (-not (Test-Path -LiteralPath (Join-Path $gameDir $levelFile) -PathType Leaf)) {
        throw "Missing Oddysee level file $levelFile in $gameDir."
    }
}
$runningGame = Get-Process -Name relive -ErrorAction SilentlyContinue |
    Where-Object Path -EQ $engine | Select-Object -First 1
if ($runningGame) {
    $runningGame | Select-Object Id, MainWindowTitle
    return
}
$game = Start-Process -FilePath $engine -ArgumentList 'AO' -WorkingDirectory $gameDir -WindowStyle Normal -PassThru
Start-Sleep -Seconds 3
$game.Refresh()
if ($game.HasExited) {
    throw "Oddysee exited with code $($game.ExitCode)."
}
$game | Select-Object Id, MainWindowTitle
```
