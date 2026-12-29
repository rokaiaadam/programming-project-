# Connect 4 - Tournament Edition (C)

Build:
`make` (or `gcc -Wall -Wextra -std=c99 -o connect4 main.c board.c game.c scoring.c history.c menu.c player.c input.c saveload.c records.c queries.c`)
Run: `./connect4` (Windows: `connect4.exe`)

Who owns what:
- rokaia: board, game, main
- hya: scoring, history
- omar: menu, player, input
- zayd: saveload
- lojine: records, queries
- everyone: common.h

Runtime files:
- `game_<id>.txt` — active save, deleted once the match ends
- `saved_games.txt` — list of IDs with saves
- `players.txt` — `Name|Age|Matches|Wins|Losses|Draws|HighestScore` (block `|` in names)
- `match_history.txt` — `GameID|DD/MM/YYYY HH:MM:SS|Mode|P1 name|P1 score|P2 name|P2 score|Outcome`

Scoring:
Checked across horizontal, vertical, and both diagonals on each move: 4 = +100, 5 = +150, 6+ = +200. Check `scoring.c` before touching undo/redo—extending a 4 to a 5 needs a clear delta so undo/redo doesn't drift.
