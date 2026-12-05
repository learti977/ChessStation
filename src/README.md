# Native PS4 application source

The first native app implementation lives in [ChessStation](ChessStation/README.md).

It uses the OpenOrbis v0.5.4 toolchain and the toolchain's shared 2D framebuffer helper. The
GitHub Actions workflow runs host chess-rule tests, builds the PS4 executable and packages it
as a PKG artifact when the build succeeds.

Do not upload credentials, OAuth tokens, console identifiers or private keys to this repository.
