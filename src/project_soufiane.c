#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "color.h"
#include "position.h"
#include "worker.h"
#include "building.h"
#include "board.h"
#include "resource.h"
#include "player.h"
#include "placement.h"

int main(void)
{
    int seed = 42;
    unsigned int player_count = 3;

    struct game_board_t board;
    struct player_t players[MAX_PLAYERS];

    srand(seed);
    create_game_board(&board);
    init_players(players, player_count);

    return 0;
}