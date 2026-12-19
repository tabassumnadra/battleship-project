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

// Read one line at a time. Old files have five numbers.
// Recalculate accuracy from hits and shots to avoid rounding errors.
int readMatch(FILE *fp, struct MatchStats *match)
{
    char line[160];
    int fields;
    double savedAccuracy;
    char extra;

    while (fgets(line, sizeof line, fp) != NULL)
    {
        fields = sscanf(line, "%3d %3d %3d %3d %3d %12lf %c",
                        &match->won, &match->difficulty, &match->turns,
                        &match->shots, &match->hits, &savedAccuracy, &extra);

        if (fields != 5 && fields != 6)
            continue;
        if (match->difficulty < EASY || match->difficulty > HARD)
            continue;
        if (match->shots < 1 || match->shots > SIZE * SIZE ||
            match->hits < 0 || match->hits > match->shots || match->hits > TOTAL)
            continue;
        if (match->won != 0 && match->won != 1)
            continue;
        if (match->won != (match->hits == TOTAL))
            continue;
        if (match->turns != 2 * match->shots - match->won)
            continue;

        match->accuracy = 100.0 * match->hits / match->shots;
        return 1;
    }
    return 0;
}

void loadStatistics(void)
{
    FILE *fp;
    struct MatchStats match;

    gamesPlayed = 0;
    gamesWon = 0;
    gamesLost = 0;
    totalShots = 0;
    totalHits = 0;
    accuracySum = 0;

    fp = fopen("history.txt", "r");
    if (fp == NULL)
        return;
    while (readMatch(fp, &match))
        addResult(match.won, match.shots, match.hits);
    fclose(fp);
}

// Append a completed match. Update totals only after saving succeeds.
void updateStatistics(struct MatchStats match)
{
    FILE *fp;
    int result;
    fp = fopen("history.txt", "a");
    if (fp == NULL)
    {
        printf("Unable to save match history. Check folder permissions.\n");
        return;
    }

    result = fprintf(fp, "%d %d %d %d %d %.2f\n",
                     match.won, match.difficulty, match.turns,
                     match.shots, match.hits, match.accuracy);
    if (fclose(fp) != 0 || result < 0)
    {
        printf("Error saving match history.\n");
        return;
    }

    addResult(match.won, match.shots, match.hits);
    printf("Match history saved successfully!\n");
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

    struct MatchStats record;
    int match = 0;

    fp = fopen("history.txt", "r");

    printf("\n================================\n");
    printf("         MATCH HISTORY\n");
    printf("================================\n");

    if (fp == NULL)
    {
        printf("No match history available.\n");
        return;
    }

    while (readMatch(fp, &record))
    {
        match++;
        printf("\nMatch %d\n", match);

        if (record.won == 1)
            printf("Winner     : Player\n");
        else
            printf("Winner     : Computer\n");

        if (record.difficulty == EASY)
            printf("Difficulty : Easy\n");
        else if (record.difficulty == MEDIUM)
            printf("Difficulty : Medium\n");
        else
            printf("Difficulty : Hard\n");

        printf("Turns      : %d\n", record.turns);
        printf("Shots      : %d\n", record.shots);
        printf("Hits       : %d\n", record.hits);
        printf("Misses     : %d\n", record.shots - record.hits);
        printf("Accuracy   : %.2f%%\n", record.accuracy);

        printf("--------------------------------\n");
    }

    if (match == 0)
        printf("No match history available.\n");

    fclose(fp);
}
