#include <stdlib.h>
#include "battleship.h"

// During a match the computer sees only its own tracking grid.
int isValidTarget(enum CellState board[SIZE][SIZE], int row, int col)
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

// Easy difficulty
void easyAttack(enum CellState board[SIZE][SIZE], int *row, int *col)
{
    int i, j, available = 0;
    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            if (isValidTarget(board, i, j))
            {
                available = 1;
            }
        }
    }
    if (available == 0)
    {
        *row = -1;
        *col = -1;
        return;
    }
    do
    {
        *row = rand() % SIZE;
        *col = rand() % SIZE;

    } while (isValidTarget(board, *row, *col) == 0);
}

// Find a target near a previous hit
int findTarget(enum CellState board[SIZE][SIZE], int *row, int *col)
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
                    return 1;
                }
                // Check down
                if (isValidTarget(board, i + 1, j))
                {
                    *row = i + 1;
                    *col = j;
                    return 1;
                }
                // Check left
                if (isValidTarget(board, i, j - 1))
                {
                    *row = i;
                    *col = j - 1;
                    return 1;
                }
                // Check right
                if (isValidTarget(board, i, j + 1))
                {
                    *row = i;
                    *col = j + 1;
                    return 1;
                }
            }
        }
    }

    return 0;
}

// Medium difficulty
void mediumAttack(enum CellState board[SIZE][SIZE], int *row, int *col)
{
    if (findTarget(board, row, col) == 0)
    {
        easyAttack(board, row, col);
    }
}

// Hard difficulty
void hardAttack(enum CellState board[SIZE][SIZE], int *row, int *col)
{
    int i, j;
    // Search near a previous hit
    if (findTarget(board, row, col) == 1)
    {
        return;
    }

    // Search using checkerboard pattern
    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            if ((i + j) % 2 == 0)
            {
                if (isValidTarget(board, i, j))
                {
                    *row = i;
                    *col = j;
                    return;
                }
            }
        }
    }
    // Search remaining cells
    easyAttack(board, row, col);
}

// Select computer attack based on difficulty
void computerTurn(enum CellState board[SIZE][SIZE], int difficulty,
                  int *row, int *col)
{
    if (difficulty == EASY)
    {
        easyAttack(board, row, col);
    }
    else if (difficulty == MEDIUM)
    {
        mediumAttack(board, row, col);
    }
    else if (difficulty == HARD)
    {
        hardAttack(board, row, col);
    }
    else
    {
        *row = -1;
        *col = -1;
    }
}
