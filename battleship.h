#ifndef BATTLESHIP_H
#define BATTLESHIP_H

#define SIZE 10
#define SHIPS 5
#define TOTAL 17

// The enum values also serve as printable console symbols.
enum CellState
{
    WATER = '~',
    SHIP = 'S',
    HIT = 'X',
    MISS = 'O',
    UNKNOWN = '?'
};

// One Board per side. Each side knows only its own ships and past shots.
struct Board
{
    enum CellState fleet[SIZE][SIZE];
    enum CellState tracking[SIZE][SIZE];
    int id[SIZE][SIZE];
};

struct MatchStats
{
    int won;
    int difficulty;
    int turns;
    int shots;
    int hits;
    double accuracy;
};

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

// Input and board functions
int readGameInput(char input[5]);
int readGameColumn(char input[5], int start, int length);
void initializeTracking(enum CellState tracking[SIZE][SIZE]);
void initializeBoard(enum CellState board[SIZE][SIZE],
                     int id[SIZE][SIZE]);

void displayBoard(enum CellState board[SIZE][SIZE],
                  int hideShips);

// Ship placement functions
int canPlaceShip(enum CellState board[SIZE][SIZE],
                 int row, int col,
                 int size, int horizontal);

int placeShipDirection(enum CellState board[SIZE][SIZE],
                       int id[SIZE][SIZE],
                       int row, int col,
                       int shipNo, int horizontal);

int manualPlacement(enum CellState board[SIZE][SIZE],
                    int id[SIZE][SIZE]);

int randomPlacement(enum CellState board[SIZE][SIZE],
                    int id[SIZE][SIZE]);

int isShipSunk(enum CellState board[SIZE][SIZE],
               int id[SIZE][SIZE], int shipNo);

// Computer attack functions
int isValidTarget(enum CellState board[SIZE][SIZE],
                  int row, int col);

void easyAttack(enum CellState board[SIZE][SIZE],
                int *row, int *col);

int findTarget(enum CellState board[SIZE][SIZE],
               int *row, int *col);

void mediumAttack(enum CellState board[SIZE][SIZE],
                  int *row, int *col);

void hardAttack(enum CellState board[SIZE][SIZE],
                int *row, int *col);

void computerTurn(enum CellState board[SIZE][SIZE],
                  int difficulty,
                  int *row, int *col);

// Game functions
int fireShot(enum CellState tracking[SIZE][SIZE],
             enum CellState fleet[SIZE][SIZE], int id[SIZE][SIZE],
             int row, int col);
void playGame(int difficulty);

// Statistics functions
void loadStatistics(void);

void updateStatistics(struct MatchStats match);

void displayStatistics(void);

void displayHistory(void);
#endif
