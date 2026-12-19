# Battleship | Human vs Computer

Chittagong Independent University · CSE 0613 111L · Structured Programming Lab · Autumn 2026
Project 3 · [Team repository](https://github.com/tabassumnadra/battleship-project)

## Build and play

Open Git Bash in the directory containing this README. Use GCC with C99 support. Each test has a separate main function, so compile only the files listed for each program.

```bash
gcc -std=c99 -Wall -Wextra main.c board_ships.c computer.c game.c stats.c -o battleship.exe
./battleship.exe
```

In Code::Blocks create a C console project with the same five C files plus battleship.h. Exclude the generated starter main and all test files from the game target. Select the C99 language standard.

1. Enter 1 to start. Choose 1 for Easy, 2 for Medium or 3 for Hard.
2. Choose manual placement (1) or random placement (2). Enter one response per line.
3. For manual placement enter a starting square and direction, such as A 1 H or B 10 V. H goes right and V goes down. Overlap and positions beyond the edge are rejected.
4. Aim at enemy waters with B7 or B 7. Lowercase works too. A repeated or invalid shot costs no turn. The player goes first.
5. Sink all five ships to win. Use menu options 2 and 3 to view statistics and history. Choose 4 to exit.

| Ship | Cells |
|---|---:|
| Carrier | 5 |
| Battleship | 4 |
| Cruiser | 3 |
| Submarine | 3 |
| Destroyer | 2 |

Your fleet shows S for ship and ~ for water. Enemy waters start with ? for unknown. Both grids show X for a hit and O for a miss. Each side has its own fleet and tracking grid. The ID array identifies which ship occupies each square.

## Computer strategies

- Easy randomly selects an untried cell.
- Medium checks the cells above, below, left and right of previous hits, then uses Easy when there is no candidate.
- Hard also prioritizes hits. Otherwise it searches cells with an even row plus column, then uses Easy. It cannot read hidden ships. Adjacent cells of a sunk ship may still be searched.

## Files

| File | Role |
|---|---|
| main.c | Menu, random seed, history loading |
| battleship.h | Constants, cell states, structures and declarations |
| board_ships.c | Coordinates, placement, ID map, display and sunk checks |
| computer.c | Target validation and three strategies |
| game.c | Alternating turns, shot resolution, win and loss |
| stats.c | Match records and cumulative statistics |

Each completed game appends one line to history.txt in the working directory. New records store player win (1 or 0), difficulty, turns by both sides, player shots, player hits and accuracy percent. Older five-number records still load. Statistics use the raw hits and shots to avoid averaging rounded values. One valid attack counts as one turn. Interrupted games are not saved. Local history is ignored by Git.

## Run the tests

```bash
gcc -std=c99 -Wall -Wextra test_board.c board_ships.c -o test_board.exe
./test_board.exe < samples/placement_input.txt
./test_board.exe < samples/sunk_input.txt
gcc -std=c99 -Wall -Wextra test_computer.c computer.c board_ships.c -o test_computer.exe
./test_computer.exe
gcc -std=c99 -Wall -Wextra test_tracking.c game.c board_ships.c computer.c stats.c -o test_tracking.exe
./test_tracking.exe
./battleship.exe < samples/menu_input.txt
```

Compare the results with samples/. Redirected input does not echo typed values. The menu sample assumes no prior matches. Test programs do not write history. See TESTS.md for validation and demonstration cases.

## Collaboration and assistance

See TEAM.md for the agreed roles. ChatGPT assisted with test code, input validation, merging game logic, the separate tracking grids, enum and structure changes, history handling, testing and documentation. Review these changes and obtain instructor approval for external code before submission. No external graphics or testing libraries are required.
