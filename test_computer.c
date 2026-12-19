// Computer strategy practice tests, prepared with ChatGPT assistance.
// Compile this file with computer.c and board_ships.c.
#include <stdio.h>
#include "battleship.h"

int failures = 0;

// Each test gives 1 for pass or 0 for fail.
void showResult(int passed)
{
    if (passed == 1)
        printf("PASS\n");
    else
    {
        printf("FAIL\n");
        failures++;
    }
}

// After a hit at A1 and a miss at B1, only A2 is left beside A1.
int testCorner(int difficulty)
{
    enum CellState board[SIZE][SIZE];
    int row = -1, col = -1;

    initializeTracking(board);
    board[0][0] = HIT;   // A1
    board[1][0] = MISS;  // B1

    computerTurn(board, difficulty, &row, &col);

    if (row == 0 && col == 1)  // A2
        return 1;

    return 0;
}

// On an empty 10 x 10 board, 50 cells have an even row + column.
int testPattern(void)
{
    enum CellState board[SIZE][SIZE];
    int row = -1, col = -1, i;

    initializeTracking(board);

    for (i = 0; i < 50; i++)
    {
        computerTurn(board, HARD, &row, &col);

        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE)
            return 0;

        if ((row + col) % 2 != 0)
            return 0;

        if (board[row][col] != UNKNOWN)
            return 0;

        board[row][col] = MISS;
    }
    return 1;
}

// Use the same five ships for Easy, Medium and Hard.
int testAllCells(int difficulty)
{
    enum CellState board[SIZE][SIZE];
    enum CellState tracking[SIZE][SIZE];
    int id[SIZE][SIZE];
    int row = -1, col = -1, i, placed;
    int hits = 0;

    initializeTracking(tracking);
    initializeBoard(board, id);

    // Place ships across rows A, C, E, G and I, starting at column 1.
    for (i = 0; i < SHIPS; i++)
    {
        placed = placeShipDirection(board, id, 2 * i, 0, i, 1);
        if (placed == 0)
            return 0;
    }

    // Keep testing after 17 hits so we can check all 100 cells.
    for (i = 0; i < SIZE * SIZE; i++)
    {
        computerTurn(tracking, difficulty, &row, &col);

        // Check the position before reading the array.
        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE)
            return 0;

        if (tracking[row][col] != UNKNOWN)
            return 0;

        if (board[row][col] == SHIP)
        {
            tracking[row][col] = HIT;
            hits++;
        }
        else
            tracking[row][col] = MISS;
    }

    // With no cells left, the computer should give (-1, -1).
    computerTurn(tracking, difficulty, &row, &col);

    if (hits == TOTAL && row == -1 && col == -1)
        return 1;

    return 0;
}

int main(void)
{
    enum CellState board[SIZE][SIZE];
    int id[SIZE][SIZE];
    int row = 0, col = 0;
    int passed;

    initializeBoard(board, id);
    board[0][0] = HIT;
    board[0][1] = MISS;
    board[0][2] = SHIP;

    printf("1. Reject positions outside the board: ");
    passed = 1;
    if (isValidTarget(board, -1, 0) == 1)
        passed = 0;
    if (isValidTarget(board, SIZE, 0) == 1)
        passed = 0;
    if (isValidTarget(board, 0, -1) == 1)
        passed = 0;
    if (isValidTarget(board, 0, SIZE) == 1)
        passed = 0;
    showResult(passed);

    printf("2. Reject old hits and misses: ");
    if (isValidTarget(board, 0, 0) == 0 && isValidTarget(board, 0, 1) == 0)
        showResult(1);
    else
        showResult(0);

    printf("3. Accept a fresh ship or water cell: ");
    if (isValidTarget(board, 0, 2) == 1 && isValidTarget(board, 9, 9) == 1)
        showResult(1);
    else
        showResult(0);

    printf("4. Reject invalid difficulty: ");
    computerTurn(board, 99, &row, &col);
    if (row == -1 && col == -1)
        showResult(1);
    else
        showResult(0);

    printf("5. Medium chooses A2: ");
    showResult(testCorner(MEDIUM));

    printf("6. Hard chooses A2: ");
    showResult(testCorner(HARD));

    printf("7. Hard checkerboard pattern: ");
    showResult(testPattern());

    printf("8. Easy checks all 100 cells: ");
    showResult(testAllCells(EASY));

    printf("9. Medium checks all 100 cells: ");
    showResult(testAllCells(MEDIUM));

    printf("10. Hard checks all 100 cells: ");
    showResult(testAllCells(HARD));

    printf("\nFailures: %d\n", failures);
    if (failures > 0)
        return 1;

    return 0;
}
