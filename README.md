# SRT Retime

> A recut video leaves an otherwise finished subtitle file drifting out of sync with the audio. SRT Retime applies a constant offset or an anchored linear drift correction, then clamps negatives, widens too-short cues and resolves overlaps while keeping the caption text intact.

**Stack:** C++

**Status:** v0.9.0 development checkpoint (2024-07-24)

## Recent checkpoints
- v0.4.0 (2021-08-02): apply constant offset and anchored drift scaling with output flag
- v0.5.0 (2021-08-08): document enforce minimum cue duration after retiming with --min-dur flag implementation notes in DEVLOG
- v0.6.0 (2021-08-17): prepare enforce minimum cue duration after retiming with --min-dur flag implementation notes in DEVLOG
- v0.7.0 (2024-07-11): enforce minimum cue duration after retiming with --min-dur flag
- v0.8.0 (2024-07-15): outline resolve overlapping cues toward the next cue with configurable gap implementation notes in DEVLOG
- v0.9.0 (2024-07-24): capture resolve overlapping cues toward the next cue with configurable gap implementation notes in DEVLOG

## Next milestone
- v0.10.0: resolve overlapping cues toward the next cue with configurable gap
