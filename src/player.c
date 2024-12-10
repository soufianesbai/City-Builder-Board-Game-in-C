#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "player.h"
#include "resource.h"

player_t *init_player(char *name, unsigned int num_workers)
{
    player_t *player;

    strncpy(player->name, name, MAX_NAME_LENGTH);
    player->name[MAX_NAME_LENGTH - 1] = '\0';

    for (int i = 0; i < NUM_RESOURCES; i++)
    {
        player->resources[i] = 0;
    }

    for (int i = 0; i < MAX_WORKERS_PER_PLAYER; i++)
    {
        player->workers[i] = (worker_t){0};
    }

    for (int i = 0; i < MAX_BUILDINGS_PER_PLAYER; i++)
    {
        player->buildings[i] = (building_t){0};
    }

    player->num_free_workers = num_workers;

    return player;
}

void update_resources(player_t *player, unsigned int change[NUM_RESOURCES])
{
    unsigned int new_resources[NUM_RESOURCES];

    resource_add(player->resources, change, new_resources);

    if (resource_le_than(new_resources, player->resources) == 0)
    {
        for (int i = 0; i < NUM_RESOURCES; i++)
        {
            player->resources[i] = new_resources[i];
        }
    }
}

int can_afford(player_t *player, building_t *building, char *action)
{
    if (strcmp(action, "activate") == 0)
    {
        return (resource_le_than(building->costs, player->resources)) && (player->num_buildings < MAX_BUILDINGS_PER_PLAYER);
    }
    else if (strcmp(action, "build") == 0)
    {
        return (resource_le_than(building->value, player->resources)) && (player->num_buildings < MAX_BUILDINGS_PER_PLAYER);
    }
}

void print_resources(player_t *player)
{
    printf("Ressources du joueur %s : ", player->name);
    for (int i = 0; i < NUM_RESOURCES; i++)
    {
        printf("%u ", player->resources[i]);
    }
    printf("\n");
}
