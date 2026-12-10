#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define SIZE 10
#define TOTAL_SHIPS 5

// Structure for ship information
struct Ship {
    char name[20];
    int size;
};

// Define five ships
struct Ship ships[TOTAL_SHIPS] = {
    {"Carrier", 5},
    {"Battleship", 4},
    {"Cruiser", 3},
    {"Submarine", 3},
    {"Destroyer", 2}
};

// Create the 10x10 game board
char board[SIZE][SIZE];

// Initialize the board with water
void initializeBoard() {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = '~';
        }
    }
}

// Display the game board
void displayBoard() {
    int i, j;

    printf("   1 2 3 4 5 6 7 8 9 10\n");

    for (i = 0; i < SIZE; i++) {
        printf("%c  ", 'A' + i);

        for (j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }

        printf("\n");
    }
}

// Check if ship can be placed
int canPlaceShip(int row, int col, int size, int horizontal) {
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

        if (r >= SIZE || c >= SIZE || board[r][c] != '~') {
            return 0;
        }
    }

    return 1;
}

// Place ship horizontally or vertically
int placeShipDirection(int row, int col, int size, int horizontal) {
    int i;

    if (!canPlaceShip(row, col, size, horizontal)) {
        return 0;
    }

    for (i = 0; i < size; i++) {
        int r = row + (horizontal ? 0 : i);
        int c = col + (horizontal ? i : 0);

        board[r][c] = 'S';
    }

    return 1;
}

// Manual ship placement
void manualPlacement() {
    int i, row, col, horizontal;
    char rowLetter, direction;

    for (i = 0; i < TOTAL_SHIPS; i++) {

        printf("\nPlace your %s (size %d)\n",
               ships[i].name, ships[i].size);

        while (1) {
            printf("Enter row (A-J), column (1-10), direction (H/V): ");

            if (scanf(" %c %d %c",
                      &rowLetter, &col, &direction) != 3) {
                printf("Invalid input. Try again.\n");

                while (getchar() != '\n');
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

            if (placeShipDirection(row, col,
                                   ships[i].size, horizontal)) {
                break;
            }

            printf("Cannot place ship there. Try another position.\n");
        }

        displayBoard();
    }
}

// Random ship placement
void randomPlacement() {
    int i, row, col, horizontal;
    int attempts;

    srand((unsigned int)time(NULL));

    for (i = 0; i < TOTAL_SHIPS; i++) {
        attempts = 0;

        while (attempts < 1000) {
            row = rand() % SIZE;
            col = rand() % SIZE;
            horizontal = rand() % 2;

            if (placeShipDirection(row, col,
                                   ships[i].size, horizontal)) {
                break;
            }

            attempts++;
        }

        if (attempts == 1000) {
            printf("Could not place all ships.\n");
            return;
        }
    }

    printf("\nRandom ship placement completed!\n");
    displayBoard();
}