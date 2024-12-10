#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "color.h"
#include "position.h"
#include "resource.h"
#include "player.h"

#define MAX_TOTAL_WORKERS (MAX_PLAYERS * MAX_WORKERS_PER_PLAYER)
#define MAX_TOTAL_BUILDINGS (MAX_PLAYERS * MAX_BUILDINGS_PER_PLAYER)

static worker_t all_workers[MAX_TOTAL_WORKERS];
static building_t all_buildings[MAX_TOTAL_BUILDINGS];
static int worker_index = 0; 
static int building_index = 0; 

void init_player(player_t *player, const char *name, unsigned int num_workers)
{
    strncpy(player->name, name, MAX_NAME_LENGTH);
    player->name[MAX_NAME_LENGTH - 1] = '\0';

    for (int i = 0; i < NUM_RESOURCES; i++)
    {
        player->resources[i] = 0;
    }

    player->num_free_workers = num_workers;
    for (unsigned int i = 0; i < num_workers; i++)
    {
        if (worker_index < MAX_TOTAL_WORKERS)
        {
            player->workers[i] = &all_workers[worker_index++];
        }
        else
        {
            printf("Erreur : Pas assez de workers disponibles.\n");
            exit(1);
        }
    }

    player->num_buildings = 0;
    for (int i = 0; i < MAX_BUILDINGS_PER_PLAYER; i++)
    {
        if (building_index < MAX_TOTAL_BUILDINGS)
        {
            player->buildings[i] = &all_buildings[building_index++];
        }
        else
        {
            player->buildings[i] = NULL; 
        }
    }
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
    return 0;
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
