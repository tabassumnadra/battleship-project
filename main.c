
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "battleship.h"

int main()
{
    int choice;
    int difficulty;

    srand(time(NULL));

    do
    {
        printf("\n================================\n");
        printf("       BATTLESHIP GAME\n");
        printf("================================\n");

        printf("1. Start New Game\n");
        printf("2. View Statistics\n");
        printf("3. Exit Game\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:

                printf("\nSelect Difficulty:\n");
                printf("1. Easy\n");
                printf("2. Medium\n");
                printf("3. Hard\n");

                printf("Enter difficulty: ");
                scanf("%d", &difficulty);

                if(difficulty == EASY ||
                   difficulty == MEDIUM ||
                   difficulty == HARD)
                {
                    playGame(difficulty);
                }
                else
                {
                    printf("\nInvalid Difficulty!\n");
                }

                break;

            case 2:

                displayStatistics();
                break;

            case 3:

                printf("\nThank you for playing!\n");
                break;

            default:

                printf("\nInvalid Choice!\n");
        }

    } while(choice != 3);

    return 0;
}
