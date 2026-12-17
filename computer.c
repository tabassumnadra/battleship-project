#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "battleship.h"

int isValidTarget(char board[SIZE][SIZE], int row, int col)
{
    if (row < 0 || row >= SIZE)
    {
        return 0;
    }

    if (col < 0 || col >= SIZE)
    {
        return 0;
    }

    if (board[row][col] == HIT || board[row][col] == MISS)
    {
        return 0;
    }

    return 1;
}

void easyAttack(char board[SIZE][SIZE], int *row, int *col)
{
    do
    {
        *row = rand() % SIZE;
        *col = rand() % SIZE;

    } while (isValidTarget(board, *row, *col) == 0);
}

