
#ifndef BATTLESHIP_H
#define BATTLESHIP_H

#define SIZE 10
#define SHIPS 5
#define TOTAL 17

#define WATER '~'
#define SHIP 'S'
#define HIT 'X'
#define MISS 'O'

#define EASY 1
#define MEDIUM 2
#define HARD 3

// Ship information
struct Ship {
    char name[20];
    int size;
};

// Shared variables
extern struct Ship ships[SHIPS];
extern char board[SIZE][SIZE];

// Board functions
void initializeBoard(void);
void displayBoard(void);

// Ship placement functions
int canPlaceShip(int row, int col, int size, int horizontal);
int placeShipDirection(int row, int col, int size, int horizontal);
void manualPlacement(void);
void randomPlacement(void);

// Computer attack functions
int isValidTarget(char board[SIZE][SIZE], int row, int col);
void easyAttack(char board[SIZE][SIZE], int *row, int *col);
int findTarget(char board[SIZE][SIZE], int *row, int *col);
void mediumAttack(char board[SIZE][SIZE], int *row, int *col);
void hardAttack(char board[SIZE][SIZE], int *row, int *col);

void computerTurn(char board[SIZE][SIZE], int difficulty,
                  int *row, int *col);

#endif
