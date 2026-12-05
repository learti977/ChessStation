# ChessStation native milestone 1

This milestone adds a native OpenOrbis application shell with:
- 1080p chessboard rendering and original pixel-font UI.
- DualShock 4 D-pad cursor, Cross to select/move, Circle to cancel, Options to reset.
- Local two-player chess rules: legal piece movement, check detection, castling, en passant,
  automatic queen promotion, checkmate and stalemate detection.
- Host-side regression tests for the opening move count and depth-2 move tree.

## Build output
The OpenOrbis Makefile generates `IV0000-CHES00001_00-CHESSSTATION0000.pkg`.
The GitHub Actions workflow downloads the pinned OpenOrbis v0.5.4 release and uploads the PKG
as a workflow artifact if compilation and packaging succeed.

This is an early local-play milestone. Online adapters, engine/coach, settings, platform selection,
session recovery and Chess.com browser integration are not implemented yet. Do not treat this
as a release-ready package until the workflow passes and it has been tested on the target PS4.
