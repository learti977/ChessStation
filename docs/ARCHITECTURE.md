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

## Planned modules
1. Move history, clocks, settings and improved accessibility.
2. Offline engine and coach; keep engine assistance out of human online games where prohibited.
3. Lichess adapter using the documented Board API, OAuth, game events, moves, chat and resign.
4. Chess.com official website launch route; PubAPI only for public read-only data.
5. Session store and recovery coordinator.

## Boundaries
- Only one online session may be active at a time.
- Do not provide engine suggestions, move automation or premove assistance during human online
  play where the platform's fair-play rules prohibit it.
- Do not scrape undocumented Chess.com endpoints or automate its website.
- UI branding and assets must be original, not copied from Chess.com or Lichess.
- Forced process termination or power loss cannot reliably run exit cleanup code.
