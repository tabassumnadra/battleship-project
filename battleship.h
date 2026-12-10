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

// Computer attack functions
int isValidTarget(char board[SIZE][SIZE], int row, int col);

void easyAttack(char board[SIZE][SIZE], int *row, int *col);

int findTarget(char board[SIZE][SIZE], int *row, int *col);

void mediumAttack(char board[SIZE][SIZE], int *row, int *col);

void hardAttack(char board[SIZE][SIZE], int *row, int *col);

void computerTurn(char board[SIZE][SIZE], int difficulty,
                  int *row, int *col);

#endif