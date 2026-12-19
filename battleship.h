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
struct Ship
{
    char name[20];
    int size;
};

// Shared variables
extern struct Ship ships[SHIPS];

// Board functions
void initializeBoard(char board[SIZE][SIZE],
                     int id[SIZE][SIZE]);

void displayBoard(char board[SIZE][SIZE],
                  int hideShips);

// Ship placement functions
int canPlaceShip(char board[SIZE][SIZE],
                 int row, int col,
                 int size, int horizontal);

int placeShipDirection(char board[SIZE][SIZE],
                       int id[SIZE][SIZE],
                       int row, int col,
                       int shipNo, int horizontal);

int manualPlacement(char board[SIZE][SIZE],
                    int id[SIZE][SIZE]);

int randomPlacement(char board[SIZE][SIZE],
                    int id[SIZE][SIZE]);

int isShipSunk(char board[SIZE][SIZE],
               int id[SIZE][SIZE], int shipNo);

// Computer attack functions
int isValidTarget(char board[SIZE][SIZE],
                  int row, int col);

void easyAttack(char board[SIZE][SIZE],
                int *row, int *col);

int findTarget(char board[SIZE][SIZE],
               int *row, int *col);

void mediumAttack(char board[SIZE][SIZE],
                  int *row, int *col);

void hardAttack(char board[SIZE][SIZE],
                int *row, int *col);

void computerTurn(char board[SIZE][SIZE],
                  int difficulty,
                  int *row, int *col);

// Game functions
void playGame(int difficulty);

// Statistics functions
void loadStatistics(void);

void updateStatistics(int won, int shots, int hits,
                      int difficulty, int turns);

void displayStatistics(void);

void displayHistory(void);
#endif