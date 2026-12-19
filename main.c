#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "battleship.h"

// Read a single menu option
static int readChoice(void)
{
    int number;
    int ch;
    int invalid = 0;

    do
    {
        ch = getchar();

        if (ch == EOF)
            return -1;

    } while (ch == ' ' || ch == '\t' ||
             ch == '\n' || ch == '\r');

    if (ch >= '0' && ch <= '9')
        number = ch - '0';
    else
    {
        number = 0;
        invalid = 1;
    }

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        if (ch != ' ' && ch != '\t' && ch != '\r')
            invalid = 1;
    }

    if (invalid)
        return 0;

    return number;
}

int main(void)
{
    int choice;
    int difficulty;

    srand((unsigned int)time(NULL));

    loadStatistics();

    do
    {
        printf("\n================================\n");
        printf("         BATTLESHIP GAME\n");
        printf("        HUMAN VS COMPUTER\n");
        printf("================================\n");

        printf("1. Start New Game\n");
        printf("2. View Statistics\n");
        printf("3. View Match History\n");
        printf("4. Exit Game\n");

        printf("\nEnter your choice: ");

        choice = readChoice();

        if (choice == -1)
            break;

        switch (choice)
        {
            case 1:

                printf("\nSelect Difficulty\n");
                printf("1. Easy\n");
                printf("2. Medium\n");
                printf("3. Hard\n");

                printf("Enter difficulty: ");

                difficulty = readChoice();

                if (difficulty == -1)
                    return 0;

                if (difficulty == EASY ||
                    difficulty == MEDIUM ||
                    difficulty == HARD)
                {
                    playGame(difficulty);
                }
                else
                {
                    printf("\nInvalid difficulty!\n");
                }

                break;

            case 2:

                displayStatistics();
                break;

            case 3:

                displayHistory();
                break;

            case 4:

                printf("\nThank you for playing!\n");
                break;

            default:

                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 4);

    return 0;
}