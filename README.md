# SRT Retime

> A recut video leaves an otherwise finished subtitle file drifting out of sync with the audio. SRT Retime applies a constant offset or an anchored linear drift correction, then clamps negatives, widens too-short cues and resolves overlaps while keeping the caption text intact.

**Stack:** C++

**Status:** v0.6.0 development checkpoint (2021-08-17)

## Recent checkpoints
- v0.1.0 (2019-11-14): add SRT timecode parsing and formatting primitives
- v0.2.0 (2020-01-20): parse SRT cue blocks and collect per-block timing errors
- v0.3.0 (2020-03-22): add canonical SRT renderer and file-loading CLI entry point
- v0.4.0 (2021-08-02): apply constant offset and anchored drift scaling with output flag
- v0.5.0 (2021-08-08): document enforce minimum cue duration after retiming with --min-dur flag implementation notes in DEVLOG
- v0.6.0 (2021-08-17): prepare enforce minimum cue duration after retiming with --min-dur flag implementation notes in DEVLOG

## Next milestone
- v0.7.0: enforce minimum cue duration after retiming with --min-dur flag
