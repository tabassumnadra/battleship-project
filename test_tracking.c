// Practice test for separate fleet and tracking grids.
// This program does not start a match or save history.
#include <stdio.h>
#include "battleship.h"

int main(void)
{
    struct Board player, computer;
    int row, col, hits;

    initializeBoard(player.fleet, player.id);
    initializeBoard(computer.fleet, computer.id);
    initializeTracking(player.tracking);
    initializeTracking(computer.tracking);

    // Put the computer's destroyer on A1 and A2.
    if (!placeShipDirection(computer.fleet, computer.id, 0, 0, 4, 1))
        return 1;
    if (player.tracking[0][0] != UNKNOWN)
        return 1;
    printf("PASS - A1 is hidden before the first shot.\n");

    hits = fireShot(player.tracking, computer.fleet, computer.id, 0, 0);
    if (hits != 1 || player.tracking[0][0] != HIT || computer.fleet[0][0] != HIT)
        return 1;
    if (isValidTarget(player.tracking, 0, 0))
        return 1;
    if (computer.tracking[0][0] != UNKNOWN || player.fleet[0][0] != WATER)
        return 1;
    printf("PASS - A hit changes only the correct two grids.\n");

    // The computer can still fire at A1 on the player's side.
    computerTurn(computer.tracking, HARD, &row, &col);
    if (row != 0 || col != 0)
        return 1;
    hits = fireShot(computer.tracking, player.fleet, player.id, row, col);
    if (hits != 0 || computer.tracking[0][0] != MISS || player.fleet[0][0] != MISS)
        return 1;
    if (player.tracking[0][0] != HIT || computer.fleet[0][0] != HIT)
        return 1;
    printf("PASS - The same coordinate can have different results on each side.\n");

    fireShot(player.tracking, computer.fleet, computer.id, 0, 1);
    if (!isShipSunk(computer.fleet, computer.id, 4))
        return 1;
    printf("PASS - Both destroyer cells were hit.\n");
    return 0;
}
