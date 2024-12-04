# SRT Retime

> A recut video leaves an otherwise finished subtitle file drifting out of sync with the audio. SRT Retime applies a constant offset or an anchored linear drift correction, then clamps negatives, widens too-short cues and resolves overlaps while keeping the caption text intact.

**Stack:** C++

**Status:** v0.11.0 development checkpoint (2024-12-04)

## Recent checkpoints
- v0.6.0 (2021-08-17): prepare enforce minimum cue duration after retiming with --min-dur flag implementation notes in DEVLOG
- v0.7.0 (2024-07-11): enforce minimum cue duration after retiming with --min-dur flag
- v0.8.0 (2024-07-15): outline resolve overlapping cues toward the next cue with configurable gap implementation notes in DEVLOG
- v0.9.0 (2024-07-24): capture resolve overlapping cues toward the next cue with configurable gap implementation notes in DEVLOG
- v0.10.0 (2024-11-25): resolve overlapping cues toward the next cue with configurable gap
- v0.11.0 (2024-12-04): document add --check mode reporting timing warnings without writing cues implementation notes in DEVLOG

## Next milestone
- v0.12.0: add --check mode reporting timing warnings without writing cues
