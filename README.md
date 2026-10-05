# SRT Retime

> A recut video leaves an otherwise finished subtitle file drifting out of sync with the audio. SRT Retime applies a constant offset or an anchored linear drift correction, then clamps negatives, widens too-short cues and resolves overlaps while keeping the caption text intact.

**Stack:** C++

**Status:** v0.17.0 development checkpoint (2026-10-05)

## Recent checkpoints
- v0.12.0 (2025-04-10): add --check mode reporting timing warnings without writing cues
- v0.13.0 (2025-04-14): expand add sample subtitle fixture exercising overlap and short cues implementation notes in DEVLOG
- v0.14.0 (2025-07-16): add sample subtitle fixture exercising overlap and short cues
- v0.15.0 (2025-07-25): outline harden subtitle parser for BOM, CRLF and position coordinate suffixes implementation notes in DEVLOG
- v0.16.0 (2026-09-24): harden subtitle parser for BOM, CRLF and position coordinate suffixes
- v0.17.0 (2026-10-05): prepare add unit tests for timecode parsing, offset clamping and drift scaling implementation notes in DEVLOG

## Next milestone
- v0.18.0: add unit tests for timecode parsing, offset clamping and drift scaling
