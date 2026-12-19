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

// Initialize board and ship ID map
void initializeBoard(char board[SIZE][SIZE], int id[SIZE][SIZE])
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
void displayBoard(char board[SIZE][SIZE], int hideShips)
{
int i, j;
char symbol;

printf("   1 2 3 4 5 6 7 8 9 10\n");

for (i = 0; i < SIZE; i++) {
    printf("%c  ", 'A' + i);

    for (j = 0; j < SIZE; j++) {
        symbol = board[i][j];

        if (hideShips && symbol == SHIP)
            symbol = WATER;

        printf("%c ", symbol);
    }

    printf("\n");
}

}

// Check if ship can be placed
int canPlaceShip(char board[SIZE][SIZE],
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
    int r = row + (horizontal ? 0 : i);
    int c = col + (horizontal ? i : 0);

    if (r >= SIZE || c >= SIZE || board[r][c] != WATER)
        return 0;
}

return 1;

}

// Place ship and store its ID
int placeShipDirection(char board[SIZE][SIZE],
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
    r = row + (horizontal ? 0 : i);
    c = col + (horizontal ? i : 0);

    board[r][c] = SHIP;
    id[r][c] = shipNo;
}

return 1;

}

// Manual ship placement
int manualPlacement(char board[SIZE][SIZE],
int id[SIZE][SIZE])
{
int i, row, col, horizontal;
char rowLetter, direction;

initializeBoard(board, id);

for (i = 0; i < SHIPS; i++) {
    printf("\nPlace your %s (size %d)\n",
           ships[i].name, ships[i].size);

    while (1) {
        printf("Enter row (A-J), column (1-10), direction (H/V): ");

        if (scanf(" %c %d %c",
                  &rowLetter, &col, &direction) != 3) {
            int ch;
            printf("Invalid input. Try again.\n");

            while ((ch = getchar()) != '\n' && ch != EOF);

            if (ch == EOF)
                return 0;

            continue;
        }

        rowLetter = toupper((unsigned char)rowLetter);
        direction = toupper((unsigned char)direction);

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
int randomPlacement(char board[SIZE][SIZE],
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
int isShipSunk(char board[SIZE][SIZE],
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
