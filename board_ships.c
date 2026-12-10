#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define SIZE 10
#define TOTAL_SHIPS 5

//Structure for ship information
struct SHIP {
    char name [20];
    int size ;
};

//Define five ships 
struct Ship ships[TOTAL_SHIPS] = 
{
    {"Carrier", 5},
    {"Battleship", 4},
    {"Cruiser", 3},
    {"Submarine", 3},
    {"Destroyer", 2}
};
