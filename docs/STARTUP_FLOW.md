# Full-version startup and account flow

This is a full-version requirement. It does not change the v0.1.0 test package.

## Startup screen

Show a simple controller-friendly landing screen with three choices:

1. **Play Offline** — start a local game without signing in.
2. **Play Online** — open the Lichess sign-in / connection flow.
3. **Settings** — choose the preferred startup mode, manage the Lichess connection, and adjust controls.

Chess.com is intentionally not offered in this version. Lichess is the only supported online platform for the initial full release.

## Lichess connection

- Use Lichess's official OAuth authorization flow; never ask the user to type their Lichess password into ChessStation.
- Request only the minimum API permissions needed for the features that are actually implemented.
- Store tokens using the safest available console storage mechanism; never print tokens in logs or commit them to the repository.
- Show clear Connected / Not connected status and the linked Lichess username where available.
- Provide Disconnect / Log out in Settings and clear locally stored credentials on logout.
- If authorization is cancelled or unavailable, return to the startup screen with an understandable message and keep offline play available.
- The exact browser/authorization handoff must be validated on real PS4 hardware before release.

## Preferred startup mode

- Default to showing the startup screen.
- Let the user optionally set Offline or Online (Lichess) as their preferred startup destination.
- If Online is preferred but the Lichess account is disconnected or authorization has expired, show the startup screen and ask the user to reconnect; do not silently fail or block offline play.
- The user can change this preference at any time in Settings.

## Online match controls: resign and draw offers

During an active Lichess match, show two clearly labelled controller-accessible actions in the side panel:

- **RESIGN** — open a confirmation prompt before sending the resignation. Only send it after the player confirms. Show a clear result message after Lichess confirms the action.
- **OFFER DRAW** — send a draw offer through the documented Lichess game API. Prevent repeated submissions while a request is pending, and show whether the offer was sent or could not be sent.

When the opponent offers a draw, display a visible pop-up panel on the side of the chessboard (not over the board), with the message **DRAW OFFERED** and two actions: **ACCEPT DRAW** and **DECLINE**. Keep the notification visible until the player chooses or the offer is no longer valid. Accepting must use Lichess's documented response/action for the active game; declining dismisses the prompt and leaves the match running. If the opponent's offer is withdrawn or the game ends, dismiss the prompt automatically.

Also show a small status message in the side panel when this player has an outstanding draw offer, such as **DRAW OFFER SENT — WAITING**. Do not treat a sent offer as an agreed draw; only show the game as drawn after Lichess confirms the result.

These controls are online-match features. Do not display them as functional in the current offline-only test build. The local game may continue to use its existing reset/back controls.

## Online session rules

- Only one active online match at a time.
- Use Lichess's documented APIs and follow its rate limits and fair-play rules.
- Do not provide engine analysis, automated moves, or engine-backed premoves during human online games.
- On an intentional in-app exit, attempt a resignation only if the active Lichess game and API state support it; report whether it succeeded.
- A crash or forced process termination may prevent resignation. On next launch, offer reconnect if the saved session is still active.

## Release boundary

This document describes intended full-version behaviour. It is not a claim that OAuth, online play, account storage, or session recovery is implemented in v0.1.0. Validate all console-specific behaviour on hardware before marking it complete.
