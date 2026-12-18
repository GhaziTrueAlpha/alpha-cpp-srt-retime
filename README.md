# SRT Retime

A recut video leaves an otherwise finished subtitle file drifting out of sync with the audio. SRT Retime applies a constant offset or an anchored linear drift correction, then clamps negatives, widens too-short cues and resolves overlaps while keeping the caption text intact.

**Stack:** C++  
**Edition:** Public  
**Maintainer:** Alpha Insiders

## Features
- Strict HH:MM:SS,mmm timecode parsing that tolerates UTF-8 BOM, CRLF line endings and X1/X2 coordinate suffixes
- Constant offset plus linear drift scaling anchored at the first cue
- Minimum-duration enforcement and gap-aware overlap resolution between consecutive cues
- --check lint mode reporting negative, zero-length, out-of-order and overlapping cues

## Quick start
```bash
Build with g++ -std=c++17 -O2 src/main.cpp src/srt.cpp -o srtretime. Try ./srtretime tests/sample.srt --check, or fix a drifting file with ./srtretime in.srt -o fixed.srt --offset -1200 --scale 1.001 --gap 40. Run unit assertions with g++ -std=c++17 src/srt.cpp tests/test_retime.cpp -o test_retime then ./test_retime.
```

## Project layout
- `CHANGELOG.md`
- `LICENSE`
- `README.md`
- `VERSION`
- `docs/DEVLOG.md`
- `src/main.cpp`
- `src/srt.cpp`
- `src/srt.hpp`
- `tests/sample.srt`
- `tests/test_retime.cpp`

## Versioning
This repository follows a versioned commit timeline: each commit in the history records a concrete milestone, starting from 0.1.0 up to v1.0.0. See `CHANGELOG.md` for the full release timeline.

## License
MIT © 2026 Alpha Insiders
