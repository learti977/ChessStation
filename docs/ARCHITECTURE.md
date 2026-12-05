# Architecture

## Target
- Console: PS4 homebrew
- Firmware target: 14.02 (hardware compatibility still needs testing)
- Build: GitHub Actions + pinned OpenOrbis v0.5.4 toolchain
- Package: `IV0000-CHES00001_00-CHESSSTATION0000.pkg`

## Implemented first milestone
1. 1080p framebuffer UI using the OpenOrbis graphics sample helper.
2. DualShock 4 D-pad cursor, Cross to select/move, Circle to cancel and Options to reset.
3. Local chess core with legal piece movement, check, castling, en passant, queen promotion,
   checkmate and stalemate.
4. Host-side tests for the initial 20 legal moves, the 400-node depth-two move tree and a short
   opening sequence.

## Planned full-version modules
1. Startup screen with Play Offline, Play Online (Lichess only), and Settings.
2. Optional preferred startup destination; offline play remains available without an account.
3. Official Lichess OAuth connection, secure token storage, account status and logout.
4. Move history, clocks, settings and improved accessibility.
5. Offline engine and coach; keep engine assistance out of human online games where prohibited.
6. Lichess adapter using the documented Board API, game events, legal move submission, chat and resign.
7. Session store and recovery coordinator.

See [STARTUP_FLOW.md](STARTUP_FLOW.md) for the full startup and login requirements.

## Boundaries
- Lichess is the only supported online platform in the initial full version; Chess.com is out of scope for now.
- Only one online session may be active at a time.
- Do not provide engine suggestions, move automation or premove assistance during human online
  play where the platform's fair-play rules prohibit it.
- Use only documented Lichess APIs and follow its authorization and rate-limit requirements.
- UI branding and assets must be original, not copied from Chess.com or Lichess.
- Forced process termination or power loss cannot reliably run exit cleanup code.
