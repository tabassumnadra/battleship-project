#include <stdio.h>
#include "battleship.h"

int gamesPlayed = 0;
int gamesWon = 0;
int gamesLost = 0;
int totalShots = 0;
int totalHits = 0;

void updateStatistics(int won, int shots, int hits)
{
    gamesPlayed++;

    if (won)
    {
        gamesWon++;
    }
    else
    {
        gamesLost++;
    }

    totalShots += shots;
    totalHits += hits;
}

void displayStatistics(void)
{
    printf("\n===== GAME STATISTICS =====\n");

    printf("Games Played: %d\n", gamesPlayed);
    printf("Games Won: %d\n", gamesWon);
    printf("Games Lost: %d\n", gamesLost);
    printf("Total Shots: %d\n", totalShots);
    printf("Total Hits: %d\n", totalHits);

    if (totalShots > 0)
    {
        printf("Accuracy: %.2f%%\n",
               (float)totalHits / totalShots * 100);
    }
    else
    {
        printf("Accuracy: 0.00%%\n");
    }
}
