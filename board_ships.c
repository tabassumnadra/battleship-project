#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "battleship.h"

// Define five ships
struct Ship ships[SHIPS] = {
    {"Carrier", 5},
    {"Battleship", 4},
    {"Cruiser", 3},
    {"Submarine", 3},
    {"Destroyer", 2}
};

// Keep up to four characters, such as B10H. Ignore spaces.
// Return -1 for end of input and 5 for a response that is too long.
int readGameInput(char input[5])
{
    int ch, count = 0;

    while (1)
    {
        ch = getchar();
        if (ch == EOF || ch == '\n')
            break;
        if (ch == ' ' || ch == '\t' || ch == '\r')
            continue;
        if (count < 5)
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
int readGameColumn(char input[5], int start, int length)
{
    if (length == start + 1 && input[start] >= '1' && input[start] <= '9')
        return input[start] - '0';
    if (length == start + 2 && input[start] == '1' && input[start + 1] == '0')
        return 10;
    return 0;
}

// Tracking stores only the outcome of our own shots.
void initializeTracking(enum CellState tracking[SIZE][SIZE])
{
    int i, j;
    for (i = 0; i < SIZE; i++)
        for (j = 0; j < SIZE; j++)
            tracking[i][j] = UNKNOWN;
}

// Initialize board and ship ID map
void initializeBoard(enum CellState board[SIZE][SIZE], int id[SIZE][SIZE])
{
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = WATER;
            id[i][j] = -1;
        }
    }

}

// Display board
void displayBoard(enum CellState board[SIZE][SIZE], int hideShips)
{
    int i, j;
    enum CellState symbol;

    printf("    1 2 3 4 5 6 7 8 9 10\n");
    printf("  +---------------------+\n");

    for (i = 0; i < SIZE; i++) {
        printf("%c | ", 'A' + i);

        for (j = 0; j < SIZE; j++) {
            symbol = board[i][j];

            if (hideShips && symbol == SHIP)
                symbol = WATER;

            printf("%c ", symbol);
        }

        printf("|\n");
    }
    printf("  +---------------------+\n");
}

// Check if ship can be placed
int canPlaceShip(enum CellState board[SIZE][SIZE],
    int row, int col, int size, int horizontal)
{
    int i;

    if (row < 0 || col < 0 ||
        row >= SIZE || col >= SIZE ||
        size <= 0 || size > SIZE ||
        (horizontal != 0 && horizontal != 1)) {
        return 0;
    }

    for (i = 0; i < size; i++) {
        int r = row, c = col;
        if (horizontal)
            c += i;
        else
            r += i;

        if (r >= SIZE || c >= SIZE || board[r][c] != WATER)
            return 0;
    }

    return 1;

}

// Place ship and store its ID
int placeShipDirection(enum CellState board[SIZE][SIZE],
    int id[SIZE][SIZE],
    int row, int col, int shipNo, int horizontal)
{
    int i, r, c;

    if (shipNo < 0 || shipNo >= SHIPS)
        return 0;

    // Prevent placing the same ship twice
    for (i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (id[i][j] == shipNo)
                return 0;
        }
    }

    if (!canPlaceShip(board, row, col,
                      ships[shipNo].size, horizontal))
        return 0;

    for (i = 0; i < ships[shipNo].size; i++) {
        r = row;
        c = col;
        if (horizontal)
            c += i;
        else
            r += i;

        board[r][c] = SHIP;
        id[r][c] = shipNo;
    }

    return 1;

}

// Manual ship placement
int manualPlacement(enum CellState board[SIZE][SIZE],
    int id[SIZE][SIZE])
{
    int i, row, col, horizontal;
    char rowLetter, direction, input[5];
    int length;

    initializeBoard(board, id);

    for (i = 0; i < SHIPS; i++) {
        printf("\nPlace your %s (size %d)\n",
               ships[i].name, ships[i].size);

        while (1) {
            printf("Enter row (A-J), column (1-10), direction (H/V): ");

            length = readGameInput(input);
            if (length == -1)
                return 0;

            if (length != 3 && length != 4) {
                printf("Invalid input. Example: A 1 H.\n");
                continue;
            }

            rowLetter = toupper((unsigned char)input[0]);
            direction = toupper((unsigned char)input[length - 1]);
            col = readGameColumn(input, 1, length - 1);
            row = rowLetter - 'A';
            col--;

            if (row < 0 || row >= SIZE ||
                col < 0 || col >= SIZE ||
                (direction != 'H' && direction != 'V')) {
                printf("Invalid position or direction. Try again.\n");
                continue;
            }

            horizontal = (direction == 'H');

            if (placeShipDirection(board, id, row, col,
                                   i, horizontal))
                break;

            printf("Cannot place ship there. Try another position.\n");
        }

        displayBoard(board, 0);
    }

    return 1;

}

// Random ship placement
int randomPlacement(enum CellState board[SIZE][SIZE],
    int id[SIZE][SIZE])
{
    int i, row, col, horizontal;
    int attempts;

    initializeBoard(board, id);

    for (i = 0; i < SHIPS; i++) {
        attempts = 0;

        while (attempts < 1000) {
            row = rand() % SIZE;
            col = rand() % SIZE;
            horizontal = rand() % 2;

            if (placeShipDirection(board, id, row, col,
                                   i, horizontal))
                break;

            attempts++;
        }

        if (attempts == 1000) {
            printf("Could not place all ships.\n");
            return 0;
        }
    }

    printf("\nRandom ship placement completed!\n");
    return 1;

}

// Check whether a ship is sunk
int isShipSunk(enum CellState board[SIZE][SIZE],
    int id[SIZE][SIZE], int shipNo)
{
    int i, j, hitCount = 0;

    if (shipNo < 0 || shipNo >= SHIPS)
        return 0;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (id[i][j] == shipNo && board[i][j] == HIT)
                hitCount++;
        }
    }

    return hitCount == ships[shipNo].size;

}
