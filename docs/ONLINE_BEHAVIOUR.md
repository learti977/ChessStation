# Online behaviour and edge cases

## Lichess
The documented Board API supports streaming game events, submitting moves, chat, abort and resign.
Use a normal user account and the documented authorization flow. Follow API rate limits and
Lichess fair-play rules. Engine assistance is forbidden in ordinary Board API human games.

## Chess.com
Chess.com's PubAPI is read-only. It does not expose game move submission, chat or resignation.
ChessStation therefore must not claim native API control of Chess.com games. Provide an official
website access route instead, subject to what the PS4 browser environment can actually launch.

## Exit semantics
- In-app Exit: attempt a Lichess resignation before leaving; show success/failure from the API.
- Chess.com: do not claim auto-resignation; use the official website's own controls.
- Forced close, power loss, kernel crash or process kill may prevent cleanup code from running.
  The app cannot reliably distinguish all these cases.
- On next launch, if a saved match was marked active, offer "Reconnect" or "Discard session".
- Recovery depends on the platform still reporting the game as active and the credentials remaining valid.
- Never send an automatic insulting or misleading chat message. If the user chooses, offer a neutral
  courtesy message on platforms where chat is supported.

## Premove policy
Premove queue is available only in offline games and modes where the platform explicitly permits it.
Disable engine-backed hints and automated move submission during human online play when prohibited.
