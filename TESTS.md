# Verification and live demo

The following checks ran on Linux with GCC in C99 mode. The game and three test executables compiled with -Wall -Wextra -Werror -pedantic. A separate run enabled bounds and undefined-behaviour checks. These are development tests. Record your own Windows results for the class demonstration.

| Check | Method and observed outcome |
|---|---|
| Board | Reject A8H for the carrier and A2V after A1H. Valid placements produce 5 ships covering 17 cells. |
| Random placement | 20 runs of the random board test passed the two-fleet check. |
| Sunk detection | A1 hit, A1 repeated, B1 miss, A2 hit. The destroyer sinks on the second distinct hit. |
| Strategy | All 10 computer checks passed, including boundary cells, adjacent targeting, parity and exhausted boards. |
| Tracking | All 4 checks passed. The same square can be a hit in one direction and a miss in the other. |
| Input | K5, A11, abc, a repeated B7 and an overlong line were rejected. J then 10 on separate lines worked. |
| Match | Six complete games covered manual and random placement at each difficulty. Both winners were observed. |
| History | Two earlier five-field records loaded. Six new matches were appended and all eight were found after restart. |
| Errors | Ending input mid-match saved no result. A blocked history path produced a save error. |

## Reproduce the important cases

1. Run the README tests. Select option 2 in test_board.exe for an additional random fleet check.
2. For the live game choose 1, 3, 1 on separate lines. Try A8H, then A1H, then A2V. The first and third attempts should fail. Finish with C1H, E1H, G1H, I1H.
3. Enter K5, A11, abc, B7, b7, C5. Only B7 and C5 should use turns. With this fleet Hard starts at A1, sees a hit and probes B1. Verify the next shot at A2. Continue until a sunk message appears.
4. Repeat on Easy. It uses random valid shots, so an individual sequence may vary. In Medium test an adjacent follow-up after a hit. Compare the algorithms as well as the output.
5. Finish a game. Record shots, hits, misses and turns. Check menu options 2 and 3, choose 4, reopen in the same directory and check again. Do this for more than one match.
6. Keep screenshots of real input, rejected moves, a sunk ship, results, saved history and each person's Git evidence. Avoid showing unrelated private information.

## Arithmetic check from the earlier two matches

15 hits in 61 shots and 17 in 63 give 32/124 = 25.81% overall. The mean of the two individual percentages is 25.79%. One win in two games gives 50%. The two games lasted 122 and 125 turns.
