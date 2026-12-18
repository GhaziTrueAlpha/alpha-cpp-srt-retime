# Changelog

All notable milestones for this project. Versions match the commit timeline.

## v0.1.0 — 2019-11-14

- add SRT timecode parsing and formatting primitives

## v0.2.0 — 2020-01-20

- parse SRT cue blocks and collect per-block timing errors

## v0.3.0 — 2020-03-22

- add canonical SRT renderer and file-loading CLI entry point

## v0.4.0 — 2021-08-02

- apply constant offset and anchored drift scaling with output flag

## v0.5.0 — 2021-08-08

- document enforce minimum cue duration after retiming with --min-dur flag implementation notes in DEVLOG

## v0.6.0 — 2021-08-17

- prepare enforce minimum cue duration after retiming with --min-dur flag implementation notes in DEVLOG

## v0.7.0 — 2024-07-11

- enforce minimum cue duration after retiming with --min-dur flag

## v0.8.0 — 2024-07-15

- outline resolve overlapping cues toward the next cue with configurable gap implementation notes in DEVLOG

## v0.9.0 — 2024-07-24

- capture resolve overlapping cues toward the next cue with configurable gap implementation notes in DEVLOG

## v0.10.0 — 2024-11-25

- resolve overlapping cues toward the next cue with configurable gap

## v0.11.0 — 2024-12-04

- document add --check mode reporting timing warnings without writing cues implementation notes in DEVLOG

## v0.12.0 — 2025-04-10

- add --check mode reporting timing warnings without writing cues

## v0.13.0 — 2025-04-14

- expand add sample subtitle fixture exercising overlap and short cues implementation notes in DEVLOG

## v0.14.0 — 2025-07-16

- add sample subtitle fixture exercising overlap and short cues

## v0.15.0 — 2025-07-25

- outline harden subtitle parser for BOM, CRLF and position coordinate suffixes implementation notes in DEVLOG

## v0.16.0 — 2026-09-24

- harden subtitle parser for BOM, CRLF and position coordinate suffixes

## v0.17.0 — 2026-10-05

- prepare add unit tests for timecode parsing, offset clamping and drift scaling implementation notes in DEVLOG

## v0.18.0 — 2026-10-25

- add unit tests for timecode parsing, offset clamping and drift scaling

## v0.19.0 — 2026-11-02

- prepare harden CLI numeric parsing and reject non-positive scale values implementation notes in DEVLOG

## v0.20.0 — 2026-11-07

- harden CLI numeric parsing and reject non-positive scale values

## v1.0.0 — 2026-12-18

- finalize retime scale guard and extend overlap and gap unit tests

## License

MIT © 2026 Alpha Insiders
