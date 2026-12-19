#include <stdio.h>
#include "battleship.h"

int gamesPlayed = 0;
int gamesWon = 0;
int gamesLost = 0;
long long totalShots = 0;
long long totalHits = 0;
double accuracySum = 0;

// Update statistics in memory
static void addResult(int won, int shots, int hits)
{
    double accuracy;

    gamesPlayed++;

    if (won == 1)
        gamesWon++;
    else
        gamesLost++;

    totalShots += shots;
    totalHits += hits;

    accuracy = (double)hits / shots * 100;
    accuracySum += accuracy;
}

// Load previous match records
void loadStatistics(void)
{
    FILE *fp;

    int won, difficulty, turns, shots, hits;

    gamesPlayed = 0;
    gamesWon = 0;
    gamesLost = 0;
    totalShots = 0;
    totalHits = 0;
    accuracySum = 0;

    fp = fopen("history.txt", "r");

    if (fp == NULL)
        return;

    while (fscanf(fp, "%d %d %d %d %d",
                  &won, &difficulty, &turns,
                  &shots, &hits) == 5)
    {
        if ((won == 0 || won == 1) &&
            shots > 0 && shots <= SIZE * SIZE &&
            hits >= 0 && hits <= shots &&
            hits <= TOTAL)
        {
            addResult(won, shots, hits);
        }
    }

    fclose(fp);
}

// Save a completed match
void updateStatistics(int won, int shots, int hits,
                      int difficulty, int turns)
{
    FILE *fp;
    int result;

    if (shots <= 0)
        return;

    addResult(won, shots, hits);

    fp = fopen("history.txt", "a");

    if (fp == NULL)
    {
        printf("\nUnable to save match history.\n");
        return;
    }

    result = fprintf(fp, "%d %d %d %d %d\n",
                     won, difficulty, turns,
                     shots, hits);

    if (fclose(fp) != 0 || result < 0)
    {
        printf("\nError saving match history.\n");
        return;
    }

    printf("\nMatch history saved successfully!\n");
}

// Display overall statistics
void displayStatistics(void)
{
    double winRate = 0;
    double accuracy = 0;
    double averageAccuracy = 0;

    if (gamesPlayed > 0)
    {
        winRate = (double)gamesWon /
                  gamesPlayed * 100;

        averageAccuracy = accuracySum /
                          gamesPlayed;
    }

    if (totalShots > 0)
    {
        accuracy = (double)totalHits /
                   totalShots * 100;
    }

    printf("\n================================\n");
    printf("        GAME STATISTICS\n");
    printf("================================\n");

    printf("Games Played     : %d\n", gamesPlayed);
    printf("Games Won        : %d\n", gamesWon);
    printf("Games Lost       : %d\n", gamesLost);
    printf("Total Shots      : %lld\n", totalShots);
    printf("Total Hits       : %lld\n", totalHits);
    printf("Win Rate         : %.2f%%\n", winRate);
    printf("Overall Accuracy : %.2f%%\n", accuracy);
    printf("Average Accuracy : %.2f%%\n",
           averageAccuracy);

    printf("================================\n");
}

// Display previous matches
void displayHistory(void)
{
    FILE *fp;

    int won, difficulty, turns, shots, hits;
    int match = 0;
    double accuracy;

    fp = fopen("history.txt", "r");

    printf("\n================================\n");
    printf("         MATCH HISTORY\n");
    printf("================================\n");

    if (fp == NULL)
    {
        printf("No match history available.\n");
        return;
    }

    while (fscanf(fp, "%d %d %d %d %d",
                  &won, &difficulty, &turns,
                  &shots, &hits) == 5)
    {
        if (shots <= 0 || shots > SIZE * SIZE ||
            hits < 0 || hits > shots ||
            hits > TOTAL ||
            (won != 0 && won != 1))
        {
            continue;
        }

        match++;

        accuracy = (double)hits / shots * 100;

        printf("\nMatch %d\n", match);

        if (won == 1)
            printf("Winner     : Player\n");
        else
            printf("Winner     : Computer\n");

        if (difficulty == EASY)
            printf("Difficulty : Easy\n");
        else if (difficulty == MEDIUM)
            printf("Difficulty : Medium\n");
        else
            printf("Difficulty : Hard\n");

        printf("Turns      : %d\n", turns);
        printf("Shots      : %d\n", shots);
        printf("Hits       : %d\n", hits);
        printf("Misses     : %d\n", shots - hits);
        printf("Accuracy   : %.2f%%\n", accuracy);

        printf("--------------------------------\n");
    }

    if (match == 0)
        printf("No match history available.\n");

    fclose(fp);
}