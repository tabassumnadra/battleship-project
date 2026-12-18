#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "battleship.h"

void playGame(int difficulty)
{
    char playerBoard[SIZE][SIZE];
    char computerBoard[SIZE][SIZE];

    int playerID[SIZE][SIZE];
    int computerID[SIZE][SIZE];

    int row, col;
    char rowLetter;
    int placementChoice;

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
    printf("Choose your option: ");

    if (scanf("%d", &placementChoice) != 1)
        return;

    if (placementChoice == 1)
    {
        if (!manualPlacement(playerBoard, playerID))
        {
            printf("Ship placement failed!\n");
            return;
        }
    }
    else if (placementChoice == 2)
    {
        if (!randomPlacement(playerBoard, playerID))
        {
            printf("Ship placement failed!\n");
            return;
        }
    }
    else
    {
        printf("Invalid choice!\n");
        return;
    }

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
            printf("\nEnter row (A-J): ");

            if (scanf(" %c", &rowLetter) != 1)
                return;

            printf("Enter column (1-10): ");

            if (scanf("%d", &col) != 1)
                return;

            rowLetter = toupper((unsigned char)rowLetter);

            row = rowLetter - 'A';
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
        updateStatistics(1, shots, hits);
    }
    else
    {
        printf("\nComputer Won! Better luck next time.\n");
        updateStatistics(0, shots, hits);
    }

    printf("\nYour total shots: %d\n", shots);
    printf("Your total hits: %d\n", hits);
}