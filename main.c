
#include <stdio.h>
#include <stdlib.h>
#include "battleship.h"

void getPlayerInput(int *row, int *col)
{
    do
    {
        printf("\nEnter row (1-10): ");
        scanf("%d", row);

        printf("Enter column (1-10): ");
        scanf("%d", col);

        if (*row < 1 || *row > SIZE ||
            *col < 1 || *col > SIZE)
        {
            printf("Invalid coordinates! Try again.\n");
        }

    } while (*row < 1 || *row > SIZE ||
             *col < 1 || *col > SIZE);

    *row = *row - 1;
    *col = *col - 1;
}
int main()
{
    int choice;
    int difficulty;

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

            if(difficulty == EASY)
            {
                printf("\nEasy Mode Selected!\n");
            }
            else if(difficulty == MEDIUM)
            {
                printf("\nMedium Mode Selected!\n");
            }
            else if(difficulty == HARD)
            {
                printf("\nHard Mode Selected!\n");
            }
            else
            {
                printf("\nInvalid Difficulty!\n");
            }

            break;

        case 2:
            printf("\nStatistics will be available soon.\n");
            break;

        case 3:
            printf("\nThank you for playing!\n");
            break;

        default:
            printf("\nInvalid Choice!\n");
    }

    return 0;
 }
