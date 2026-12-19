// Tracking grids, input and merge changes prepared with ChatGPT assistance.
#include <stdio.h>
#include <ctype.h>
#include "battleship.h"

// One valid shot changes two cells: the defender's fleet and our tracking grid.
int fireShot(enum CellState tracking[SIZE][SIZE],
             enum CellState fleet[SIZE][SIZE], int id[SIZE][SIZE],
             int row, int col)
{
    int shipNo;

    if (fleet[row][col] == WATER)
    {
        fleet[row][col] = MISS;
        tracking[row][col] = MISS;
        printf("Miss!\n");
        return 0;
    }

    fleet[row][col] = HIT;
    tracking[row][col] = HIT;
    printf("Hit!\n");
    shipNo = id[row][col];
    if (isShipSunk(fleet, id, shipNo))
        printf("Ship sunk! %s destroyed.\n", ships[shipNo].name);
    return 1;
}

void playGame(int difficulty)
{
    struct Board player, computer;
    struct MatchStats match = {0};
    int row, col, length;
    int computerHits = 0;
    char input[5], choice, rowLetter;

    match.difficulty = difficulty;
    initializeTracking(player.tracking);
    initializeTracking(computer.tracking);

    printf("\nStarting Battleship Game!\n");
    if (difficulty == EASY)
        printf("Difficulty: Easy\n");
    else if (difficulty == MEDIUM)
        printf("Difficulty: Medium\n");
    else
        printf("Difficulty: Hard\n");

    printf("S = ship   ~ = water   ? = unknown   X = hit   O = miss\n");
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
        if (!manualPlacement(player.fleet, player.id))
        {
            printf("Ship placement failed!\n");
            return;
        }

    }
    else if (!randomPlacement(player.fleet, player.id))
    {
        printf("Ship placement failed!\n");
        return;
    }

    printf("\nYour Board:\n");
    displayBoard(player.fleet, 0);

    // Computer ship placement
    printf("\nComputer is placing ships...\n");

    if (!randomPlacement(computer.fleet, computer.id))
    {
        printf("Computer ship placement failed!\n");
        return;
    }

    while (match.hits < TOTAL && computerHits < TOTAL)
    {
        printf("\nYOUR TURN  |  Enemy waters\n");
        displayBoard(player.tracking, 1);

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

            if (isValidTarget(player.tracking, row, col))
                break;

            printf("Invalid target! Try again.\n");
        }

        printf("You attack %c%d. ", 'A' + row, col + 1);
        match.shots++;
        match.turns++;
        match.hits += fireShot(player.tracking, computer.fleet, computer.id, row, col);

        if (match.hits == TOTAL)
            break;

        // Target selection never sees the player's hidden fleet.
        computerTurn(computer.tracking, difficulty, &row, &col);
        if (!isValidTarget(computer.tracking, row, col))
        {
            printf("No valid computer target. Match cancelled.\n");
            return;
        }

        printf("Computer attacks %c%d. ", 'A' + row, col + 1);
        match.turns++;
        computerHits += fireShot(computer.tracking, player.fleet, player.id, row, col);

        printf("\nYour fleet\n");
        displayBoard(player.fleet, 0);
    }

    printf("\n========== GAME OVER ==========\n");
    if (match.hits == TOTAL)
    {
        match.won = 1;
        printf("Congratulations! You Won!\n");
    }
    else
        printf("Computer Won! Better luck next time.\n");

    match.accuracy = 100.0 * match.hits / match.shots;
    printf("Your total shots: %d\n", match.shots);
    printf("Your total hits: %d\n", match.hits);
    printf("Your total misses: %d\n", match.shots - match.hits);
    printf("Your accuracy: %.2f%%\n", match.accuracy);
    updateStatistics(match);
}
