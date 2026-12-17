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

void mediumAttack(char board[SIZE][SIZE], int *row, int *col)
{
    int i, j;

    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            if (board[i][j] == HIT)
            {
                // Check up
                if (isValidTarget(board, i - 1, j))
                {
                    *row = i - 1;
                    *col = j;
                    return;
                }

                // Check down
                if (isValidTarget(board, i + 1, j))
                {
                    *row = i + 1;
                    *col = j;
                    return;
                }

                // Check left
                if (isValidTarget(board, i, j - 1))
                {
                    *row = i;
                    *col = j - 1;
                    return;
                }

                // Check right
                if (isValidTarget(board, i, j + 1))
                {
                    *row = i;
                    *col = j + 1;
                    return;
                }
            }
        }
    }

    easyAttack(board, row, col);
}

