// Standalone test only. Exclude this file from the final game build.
// gcc -std=c11 -Wall -Wextra board_ships.c test_board.c -o test_board.exe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "battleship.h"

// Check the length of every ship, including both length-3 ships.
int checkFleet(enum CellState board[SIZE][SIZE], int id[SIZE][SIZE])
{
    int count[SHIPS] = {0};
    int i, j, number;
    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            number = id[i][j];
            if (board[i][j] == SHIP)
            {
                if (number < 0 || number >= SHIPS)
                    return 0;
                count[number]++;
            }
            else if (board[i][j] != WATER || number != -1)
                return 0;
        }
    }
    for (i = 0; i < SHIPS; i++)
        if (count[i] != ships[i].size)
            return 0;
    return 1;
}

// Example for Sahira. Call this logic only once for each valid shot.
void testShot(enum CellState board[SIZE][SIZE], int id[SIZE][SIZE], int row, int col)
{
    int shipNo;
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE)
    {
        printf("Outside the board.\n");
        return;
    }
    if (board[row][col] == HIT || board[row][col] == MISS)
    {
        printf("Already attacked.\n");
        return;
    }
    if (board[row][col] == WATER)
    {
        board[row][col] = MISS;
        printf("Miss!\n");
        return;
    }

    shipNo = id[row][col];
    board[row][col] = HIT;
    printf("Hit!\n");
    if (isShipSunk(board, id, shipNo))
        printf("%s sunk!\n", ships[shipNo].name);
}

int main(void)
{
    enum CellState playerBoard[SIZE][SIZE], computerBoard[SIZE][SIZE];
    int playerId[SIZE][SIZE], computerId[SIZE][SIZE];
    int success;
    char choice[20];

    srand((unsigned int)time(NULL));
    printf("1. Manual placement\n2. Random placement\n3. Check hit, miss and sunk\n");
    if (fgets(choice, sizeof choice, stdin) == NULL)
        return 1;

    if (choice[0] == '3')
    {
        initializeBoard(computerBoard, computerId);
        // Ship 4 is the Destroyer. Its two cells are A1 and A2.
        placeShipDirection(computerBoard, computerId, 0, 0, 4, 1);
        testShot(computerBoard, computerId, 0, 0);
        testShot(computerBoard, computerId, 0, 0);
        testShot(computerBoard, computerId, 1, 0);
        testShot(computerBoard, computerId, 0, 1);
        displayBoard(computerBoard, 1);
        if (isShipSunk(computerBoard, computerId, 4))
            return 0;
        return 1;
    }

    if (choice[0] == '1')
        success = manualPlacement(playerBoard, playerId);
    else if (choice[0] == '2')
        success = randomPlacement(playerBoard, playerId);
    else
    {
        printf("Invalid choice.\n");
        return 1;
    }

    if (!success || !randomPlacement(computerBoard, computerId))
    {
        printf("Placement incomplete.\n");
        return 1;
    }
    if (!checkFleet(playerBoard, playerId) || !checkFleet(computerBoard, computerId))
    {
        printf("Fleet check failed.\n");
        return 1;
    }

    printf("Both fleets passed. Each has 5 ships and 17 ship cells.\n");
    printf("Your board\n");
    displayBoard(playerBoard, 0);
    printf("Computer board (ships hidden)\n");
    displayBoard(computerBoard, 1);
    return 0;
}
