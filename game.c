

#include <stdio.h>
#include <stdlib.h>
#include "battleship.h"

void playGame(int difficulty)
{
    char playerBoard[SIZE][SIZE];
    char computerBoard[SIZE][SIZE];

    int playerID[SIZE][SIZE];
    int computerID[SIZE][SIZE];

    int row, col;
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

    printf("\nPlace your ships:\n");

    if (!manualPlacement(playerBoard, playerID))
    {
        printf("Ship placement failed!\n");
        return;
    }

    printf("\nComputer is placing ships...\n");

    if (!randomPlacement(computerBoard, computerID))
    {
        printf("Computer ship placement failed!\n");
        return;
    }

    while (hits < TOTAL && computerHits < TOTAL)
    {
        printf("\n========== YOUR TURN ==========\n");

        displayBoard(computerBoard, 1);

        while (1)
        {
            printf("\nEnter row (1-10): ");

            if (scanf("%d", &row) != 1)
                return;

            printf("Enter column (1-10): ");

            if (scanf("%d", &col) != 1)
                return;

            row--;
            col--;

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
        }
        else
        {
            computerBoard[row][col] = MISS;
            printf("\nMiss! No ship here.\n");
        }

        if (hits == TOTAL)
            break;

        printf("\n========== COMPUTER'S TURN ==========\n");

        computerTurn(playerBoard, difficulty,
                     &computerRow, &computerCol);

        if (computerRow != -1 && computerCol != -1)
        {
            printf("Computer attacks Row %d, Column %d\n",
                   computerRow + 1, computerCol + 1);

            if (playerBoard[computerRow][computerCol] == SHIP)
            {
                playerBoard[computerRow][computerCol] = HIT;
                computerHits++;

                printf("Computer hit your ship!\n");
            }
            else
            {
                playerBoard[computerRow][computerCol] = MISS;

                printf("Computer missed!\n");
            }
        }

        displayBoard(playerBoard, 0);
    }

    printf("\n========== GAME OVER ==========\n");

    if (hits == TOTAL)
    {
        printf("\nCongratulations! You Won!\n");
       updateStatistics(1, shots, hits,
                 difficulty, shots * 2 - 1);
    }
    else
    {
        printf("\nComputer Won! Better luck next time.\n");
       updateStatistics(0, shots, hits,
                 difficulty, shots * 2);
    }

    printf("\nYour total shots: %d\n", shots);
    printf("Your total hits: %d\n", hits);
printf("Your total misses: %d\n", shots - hits);

if (shots > 0)
{
    printf("Your accuracy: %.2f%%\n",
           (double)hits / shots * 100);
}
}
