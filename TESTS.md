# Battleship | Testing and Validation

## Testing Environment

- Operating System: Windows
- Programming Language: C
- Compiler: GCC
- C Standard: C99
- Terminal: Git Bash

## Test Cases

| Test Case | Expected Result |
|---|---|
| Board initialization | All cells are initialized correctly. |
| Manual ship placement | Ships are placed according to the player's input. |
| Random ship placement | Five ships occupy 17 cells without overlapping. |
| Invalid placement | Overlapping ships and out-of-bounds positions are rejected. |
| Target validation | Invalid and repeated coordinates are rejected. |
| Hit detection | A successful attack is marked with X. |
| Miss detection | An unsuccessful attack is marked with O. |
| Ship destruction | A ship sinks when all its cells are hit. |
| Easy difficulty | The computer selects random valid targets. |
| Medium difficulty | The computer checks adjacent cells after a hit. |
| Hard difficulty | The computer uses a checkerboard search and prioritizes previous hits. |
| Tracking boards | Unattacked enemy cells remain hidden. |
| Game completion | The first side to destroy all five ships wins. |
| Match history | Completed matches are saved and retrieved successfully. |
| Statistics | Win rate, hits, misses and accuracy are calculated correctly. |

## Test Files

| File | Purpose |
|---|---|
| test_board.c | Tests board initialization, ship placement and ship destruction. |
| test_computer.c | Tests computer attack strategies and target validation. |
| test_tracking.c | Tests separate tracking boards, hits, misses and sunk detection. |

## Sample Test Results

- All 10 computer strategy tests passed.
- All 4 tracking board tests passed.
- Random placement produced five ships covering 17 cells on each board.

## Sample Match Statistics

| Statistic | Result |
|---|---|
| Games Played | 2 |
| Games Won | 1 |
| Games Lost | 1 |
| Total Shots | 124 |
| Total Hits | 32 |
| Total Misses | 92 |
| Win Rate | 50.00% |
| Overall Accuracy | 25.81% |
| Average Accuracy | 25.79% |

## Running the Tests

Compilation and execution instructions are available in
[README.md](README.md).

Sample inputs and outputs are available in the
[samples](samples/) directory.
