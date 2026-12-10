#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define SIZE 10
#define TOTAL_SHIPS 5

//Structure for ship information
struct SHIP {
    char name [20];
    int size ;
};

//Define five ships 
struct Ship ships[TOTAL_SHIPS] = 
{
    {"Carrier", 5},
    {"Battleship", 4},
    {"Cruiser", 3},
    {"Submarine", 3},
    {"Destroyer", 2}
};
//Create the 10x10 game board
char board [SIZE][SIZE];

//Initialize every cell with water 
void initializeBoard() {
    int i, j;
    for (i=0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++ ) {
            board[i][j] = '~';
        }
    }
}

//Place a ship on the board
void placeShip(int row, int col) {
    board[row][col] = 'S';
}

//Display the game board
void displayBoard() {
    int i, j;
    printf("   1 2 3 4 5 6 7 8 9 10\n");

    for (i = 0; i < SIZE; i++) {
        printf("%c ", 'A' + i);
        
        for(j = 0; j < SIZE; j++) {
            printf("%C ",board[i][j]);
        }
        printf("\n");
    }
}

//Check if ship can be placed
int canPlaceShip(int row, int col, int size, int horizontal) {
    int i;
    if (row < 0 || col < 0) {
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

void placeShipDirection(int row, int col, int size, int horizontal) {
    int i;
    if (canPlaceShip(row, col, size, horizontal)) {
        for (i = 0; i < size; i++) {
            int r = row + (horizontal ? 0 : i);
            int c = col + (horizontal ? i : 0);

            board[r][c] = 'S';

        }
    }
}
