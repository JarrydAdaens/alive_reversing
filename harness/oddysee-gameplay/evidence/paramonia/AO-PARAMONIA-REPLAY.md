# Paramonia native replay evidence

The segment starts from the [timed-mine fixture recipe](AO-PARAMONIA-001.md)
at level 2018, path 1, camera 3. The script takes a QuikSave after Abe settles
on the floor. This gives the death and the later F6 load the same valid start.
The [keyboard sequence](../../scenarios/paramonia-replay-keys.json) and
[ordered expectations](../../scenarios/paramonia-replay-expectations.json)
are the inputs to the runner documented in the [harness readme](../../README.md#native-paramonia-replay).

| Checkpoint | Replay step | World frame | Epoch | Camera |
| --- | ---: | ---: | ---: | ---: |
| Named fixture restored | 9 | 1 | 0 | 3 |
| Mine kills Abe | 167 | 158 | 0 | 3 |
| Death restores Abe alive | 317 | 43 | 1 | 3 |
| Pause opens | 420 | 144 | 1 | 3 |
| Pause closes after menu input | 437 | 144 | 1 | 3 |
| Abe reaches the left camera | 493 | 199 | 1 | 2 |
| F6 restores the saved position | 521 | 43 | 2 | 3 |

On 4 December 2026 the capture and all three rendered playbacks completed at
step 550 with the same state trace and seven ordered checkpoints. The
playbacks overlapped in separate disposable stages. The normal runs took
20.935 s and 20.936 s, and the uncapped run took 3.259 s. The measured
normal-to-uncapped ratio was 6.42×, including process startup and shutdown.
The runner made zero model calls.

The capture passed fixture keyboard scancodes through the game binding
handlers. Playback reproduced the recorded key events and mapped pad masks.
The second normal playback also received targeted Windows Escape and F6
messages. Its SDL event pump logged both presses and releases as ignored,
and the other instances logged none. Strict replay keeps physical controllers
closed. A physical controller mapping check remains open. The separate mutated recording exited
with status 1 at step 2 and byte 126, where the first expected gameplay state
had been changed.

A malformed named fixture produced `fixture_load_failed` with no completion
marker. The [negative capture report](../../runs/replay-e87db70952974b29b6e29db15f0abd0e/report.json)
records the runner rejecting the capture.

| Artifact | Identity |
| --- | --- |
| Source base | `af014a6fe740cd653db760709061240d7cbec4c4` |
| Tracked input diff SHA-256 | `207d958295d9176a53fe2ac597923fdb491c68c4ba22c03173b184487b983dca` |
| Windows Debug executable SHA-256 | `36933da0c81ec01ababf7965d0f76133bc697cf514f469c88d0acccc9a9cd5d9` |
| SDL3 DLL SHA-256 | `9fa7bcb4c3667bfe4cf5e5b740a1da708151af0d499c2d0afee50c9874ba181c` |
| Generated fixture SHA-256 | `d3525e86beda8f094f603d67ed096263b121803a922e7456f5206c9ee31236d3` |
| Native recording SHA-256 | `144175c57d7e6b89282ed5b40e79c97778496ac2f56b3fe6a9a23142f3e9b59b` |
| [Local replay report](../../runs/replay-77ad82fd875e4a82b65369f4e23f549a/report.json) SHA-256 | `7719aea06e5b67d4484737a43f872b0b8eeaf16d4fca7d55a26d7d3573d5c142` |

The Windows Debug game and test targets built. CTest passed its one suite
with 153 passing engine tests and two disabled tests. The local report
retains the stock data hashes, conversion digest, stage paths, run logs and
exact profiler settings. This is fixture segment coverage.
