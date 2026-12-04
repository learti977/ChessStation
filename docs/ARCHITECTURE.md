# Architecture

## Target
- Console: PS4 homebrew
- Firmware target: 14.02 (must be verified on hardware)
- Build: GitHub Actions + OpenOrbis toolchain
- Deliverable: homebrew package appropriate for the user's console setup

## Modules
1. UI shell: 1080p TV layout, DualShock navigation, accessibility and settings.
2. Chess core: legal move generation, FEN/PGN, clocks, promotion, repetition and draw rules.
3. Offline engine: separately packaged Stockfish build; coaching and analysis only in offline,
   post-game or otherwise permitted contexts.
4. Lichess adapter: OAuth/token storage, Board API event stream, moves, chat, resign and reconnect.
5. Chess.com access: launch official Chess.com website experience; PubAPI for public read-only data.
6. Session store: atomic persistence of platform, game ID, color, last known FEN, clocks and last
   received event. Never persist access tokens in plaintext logs.
7. Exit/recovery coordinator: explicit in-app exit path tries to resign where supported; startup
   offers recovery when a previously active match was recorded.

## Important boundaries
- Only one online session may be active at a time.
- Do not provide engine suggestions, move automation or premove assistance during human online
  games where the platform's fair-play rules prohibit it.
- Do not scrape undocumented Chess.com endpoints or automate its website.
- UI branding and assets must be original, not copied from Chess.com or Lichess.
