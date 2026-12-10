#include <stdio.h>
#include "battleship.h"


int main() {
    int choice;

    initializeBoard();

    printf("1. Manual Ship Placement\n");
    printf("2. Random Ship Placement\n");
    printf("Choose an option: ");

    scanf("%d", &choice);

    if (choice == 1) {
        manualPlacement();
    }
    else if (choice == 2) {
        randomPlacement();
    }
    else {
        printf("Invalid choice!\n");
    }

    return 0;
}