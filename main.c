#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "battleship.h"

int main(void)
{
char playerBoard[SIZE][SIZE];
char computerBoard[SIZE][SIZE];

int playerId[SIZE][SIZE];
int computerId[SIZE][SIZE];

int choice;

srand((unsigned int)time(NULL));

printf("1. Manual Ship Placement\n");
printf("2. Random Ship Placement\n");
printf("Choose an option: ");

scanf("%d", &choice);

if (choice == 1)
{
    if (!manualPlacement(playerBoard, playerId))
    {
        printf("Player placement failed!\n");
        return 1;
    }
}
else if (choice == 2)
{
    if (!randomPlacement(playerBoard, playerId))
    {
        printf("Player placement failed!\n");
        return 1;
    }
}
else
{
    printf("Invalid choice!\n");
    return 1;
}

if (!randomPlacement(computerBoard, computerId))
{
    printf("Computer placement failed!\n");
    return 1;
}

printf("\nYour Board:\n");
displayBoard(playerBoard, 0);

printf("\nComputer Board:\n");
displayBoard(computerBoard, 1);

return 0;

}