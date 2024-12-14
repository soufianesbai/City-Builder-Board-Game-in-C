#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "player.h"
#include "resource.h"
#include "worker.h"
#include "building.h"

void init_players(unsigned int num_players, unsigned int num_workers, player_t array_players[MAX_PLAYERS]) 
{
    int used_colors[MAX_COLORS] = {0};

    for (unsigned int i = 0; i < num_players; i++) 
    {
        player_t *player = &array_players[i];

        enum color_t color = rand() % MAX_COLORS;

        while (used_colors[color]) {
            color = rand() % MAX_COLORS;
        }
        
        used_colors[color] = 1;
        player->color = color;

        for (int j = 0; j < NUM_RESOURCES; j++) {
            player->resources[j] = 0;
        }

        for (unsigned int j = 0; j < num_workers; j++) {
            init_worker(&player->workers[j]);
        }

        for (int j = 0; j < MAX_BUILDINGS_PER_PLAYER; j++) {
            player->buildings[j] = NULL;
        }

        player->num_free_workers = num_workers;
        player->num_buildings = 0;
        player->is_eliminated = 0;
        player->player_index = i;
    }
}
