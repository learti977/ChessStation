# ChessStation

ChessStation is a PS4 homebrew chess project targeting a test device on firmware 14.02.

## Current milestone
The first native milestone contains a 1080p chessboard UI, DualShock 4 cursor controls and a local
two-player chess rules core. It supports legal moves, check detection, castling, en passant,
automatic queen promotion, checkmate and stalemate detection.

**This is an early development build, not a finished release.** It has not yet been verified on
physical PS4 hardware. The cloud workflow runs host-side chess tests, builds an OpenOrbis PKG and
uploads the package as a GitHub Actions artifact when successful.

## Planned next milestones
- Improve local game UX, move history, clocks and settings.
- Add an offline engine and coach.
- Add Lichess integration using its documented API, with engine assistance disabled during human
  online games where its fair-play rules prohibit it.
- Add an official Chess.com website launch route if the PS4 browser environment supports it.
- Add session recovery and platform-specific exit handling.

Chess.com public API access is read-only; it does not provide game move submission, resignation or
chat. ChessStation will not scrape undocumented endpoints or automate the Chess.com website.

## Build
Push to `main` or run **Actions → ChessStation native PS4 build → Run workflow**.
On success, download the `ChessStation-PS4-PKG` artifact from that workflow run.

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md),
[docs/ONLINE_BEHAVIOUR.md](docs/ONLINE_BEHAVIOUR.md) and
[src/ChessStation/README.md](src/ChessStation/README.md).
