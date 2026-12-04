# ChessStation (starter repository)

ChessStation is a planned PS4 homebrew chess application targeting firmware 14.02.

**This is an architecture/build scaffold, not a finished application or installable PKG.**
The native PS4 frontend, tested SDK integration, chess engine port, platform authentication,
and online-game implementation still need to be developed and validated.

## Planned modes
- Offline chess against a local engine, with coaching and analysis.
- Lichess online play through the documented Board API, with engine assistance disabled.
- Chess.com access through its official website experience; the public API is read-only and
  cannot submit moves, resign, or send chat messages.

## Build
The GitHub Actions workflow is a starting point for an OpenOrbis build. It deliberately
does not claim to produce a PKG until a valid native PS4 target and packaging manifest
have been added and tested.

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) and [docs/ONLINE_BEHAVIOUR.md](docs/ONLINE_BEHAVIOUR.md).
