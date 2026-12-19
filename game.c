#include <stdio.h>
#include <ctype.h>
#include "battleship.h"

// Merge and input checks prepared with ChatGPT assistance.
// Keep up to three characters, such as B10. Ignore spaces.
// Return -1 for end of input and 4 for a response that is too long.
int readGameInput(char input[4])
{
    int ch, count = 0;

    while (1)
    {
        ch = getchar();
        if (ch == EOF || ch == '\n')
            break;
        if (ch == ' ' || ch == '\t' || ch == '\r')
            continue;
        if (count < 4)
        {
            input[count] = ch;
            count++;
        }
    }

    if (ch == EOF && count == 0)
        return -1;
    return count;
}

// Return the column number from 1 to 10, or 0 for an invalid column.
int readGameColumn(char input[4], int start, int length)
{
    if (length == start + 1 && input[start] >= '1' && input[start] <= '9')
        return input[start] - '0';
    if (length == start + 2 && input[start] == '1' && input[start + 1] == '0')
        return 10;
    return 0;
}

void playGame(int difficulty)
{
    char playerBoard[SIZE][SIZE];
    char computerBoard[SIZE][SIZE];

    int playerID[SIZE][SIZE];
    int computerID[SIZE][SIZE];

    int row, col;
    char rowLetter;
    char input[4], choice;
    int length, ch;

    int computerRow, computerCol;

    int shots = 0;
    int hits = 0;
    int computerHits = 0;

    printf("\nStarting Battleship Game!\n");

    if (difficulty == EASY)
        printf("Difficulty: Easy\n");
    else if (difficulty == MEDIUM)
        printf("Difficulty: Medium\n");
    else if (difficulty == HARD)
        printf("Difficulty: Hard\n");

    initializeBoard(playerBoard, playerID);
    initializeBoard(computerBoard, computerID);

    // Player ship placement
    printf("\nPlace your ships:\n");
    printf("1. Manual Placement\n");
    printf("2. Random Placement\n");
    while (1)
    {
        printf("Choose your option: ");
        length = readGameInput(input);
        if (length == -1)
            return;
        if (length == 1 && (input[0] == '1' || input[0] == '2'))
        {
            choice = input[0];
            break;
        }

        printf("Invalid choice! Enter 1 or 2.\n");
    }

    if (choice == '1')
    {
        if (!manualPlacement(playerBoard, playerID))
        {
            printf("Ship placement failed!\n");
            return;
        }

        // Manual placement uses scanf, so finish the last input line.
        do
        {
            ch = getchar();
        } while (ch != '\n' && ch != EOF);
    }
    else if (!randomPlacement(playerBoard, playerID))
    {
        printf("Ship placement failed!\n");
        return;
    }

    printf("\nYour Board:\n");
    displayBoard(playerBoard, 0);

    // Computer ship placement
    printf("\nComputer is placing ships...\n");

    if (!randomPlacement(computerBoard, computerID))
    {
        printf("Computer ship placement failed!\n");
        return;
    }

    // Main game loop
    while (hits < TOTAL && computerHits < TOTAL)
    {
        printf("\n========== YOUR TURN ==========\n");

        displayBoard(computerBoard, 1);

        // Player attacks
        while (1)
        {
            printf("\nEnter target (A1-J10, e.g. B7): ");
            length = readGameInput(input);
            if (length == -1)
                return;
            if (length == 0 || length > 3)
            {
                printf("Invalid target! Try again.\n");
                continue;
            }

            rowLetter = toupper((unsigned char)input[0]);
            row = rowLetter - 'A';
            if (row < 0 || row >= SIZE)
            {
                printf("Invalid target! Try again.\n");
                continue;
            }

            // Accept B7, B 7, or B and 7 on separate lines.
            if (length == 1)
            {
                printf("Enter column (1-10): ");
                length = readGameInput(input);
                if (length == -1)
                    return;
                col = readGameColumn(input, 0, length);
            }
            else
                col = readGameColumn(input, 1, length);

            col--;  // Board indexes start at zero.

            if (isValidTarget(computerBoard, row, col))
                break;

            printf("Invalid target! Try again.\n");
        }

        shots++;

        if (computerBoard[row][col] == SHIP)
        {
            computerBoard[row][col] = HIT;
            hits++;

            printf("\nHit! You found a ship!\n");

            int shipNo = computerID[row][col];

            if (isShipSunk(computerBoard, computerID, shipNo))
            {
                printf("\nYou destroyed the %s!\n",
                       ships[shipNo].name);
            }
        }
        else
        {
            computerBoard[row][col] = MISS;

            printf("\nMiss! No ship here.\n");
        }

        if (hits == TOTAL)
            break;

        // Computer attacks
        printf("\n========== COMPUTER'S TURN ==========\n");

        computerTurn(playerBoard, difficulty,
                     &computerRow, &computerCol);

        if (computerRow >= 0 && computerRow < SIZE &&
            computerCol >= 0 && computerCol < SIZE)
        {
            printf("Computer attacks Row %c, Column %d\n",
                   'A' + computerRow, computerCol + 1);

            if (playerBoard[computerRow][computerCol] == SHIP)
            {
                playerBoard[computerRow][computerCol] = HIT;
                computerHits++;

                printf("Computer hit your ship!\n");

                int shipNo = playerID[computerRow][computerCol];

                if (isShipSunk(playerBoard, playerID, shipNo))
                {
                    printf("Computer destroyed your %s!\n",
                           ships[shipNo].name);
                }
            }
            else
            {
                playerBoard[computerRow][computerCol] = MISS;

                printf("Computer missed!\n");
            }
        }

        printf("\nYour Board:\n");
        displayBoard(playerBoard, 0);
    }

    // Game over
    printf("\n========== GAME OVER ==========\n");
    if (hits == TOTAL)
    {
        printf("\nCongratulations! You Won!\n");
        updateStatistics(1, shots, hits, difficulty, shots * 2 - 1);
    }
    else
    {
        printf("\nComputer Won! Better luck next time.\n");
        updateStatistics(0, shots, hits, difficulty, shots * 2);
    }
    printf("\nYour total shots: %d\n", shots);
    printf("Your total hits: %d\n", hits);
    printf("Your total misses: %d\n", shots - hits);
    if (shots > 0)
        printf("Your accuracy: %.2f%%\n", (double)hits / shots * 100);
}
