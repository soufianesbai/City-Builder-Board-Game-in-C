#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "color.h"
#include "position.h"
#include "resource.h"
#include "worker.h"
#include "building.h"
#include "player.h"

void init_players(unsigned int num_players, unsigned int num_workers, player_t players[MAX_PLAYERS]) 
{
    int used_colors[MAX_COLORS] = {0};

    for (unsigned int i = 0; i < num_players; i++) 
    {
        player_t *player = &players[i];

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
    return -1;
}

void is_winner(unsigned int num_players, player_t players[MAX_PLAYERS]) {
    unsigned int max_gold = 0;
    unsigned int num_winners = 0;
    player_t *winner = NULL; 
    player_t *winners[MAX_PLAYERS]; 

    for (unsigned int i = 0; i < num_players; i++) {
        player_t *player = &players[i]; 
        if (player->resources[GOLD] > max_gold) {
            max_gold = player->resources[GOLD];
            winner = player; 
        }
    }

    for (unsigned int i = 0; i < num_players; i++) {
        player_t *player = &players[i];
        if (player->resources[GOLD] == max_gold) {
            winners[num_winners++] = player; 
        }
    }

    if (num_winners == 1) {
        printf("%s is the WINNER by GOLD\n", color_to_string(winner->color));
    } else {
        printf("There is a tie between %d players for the maximum gold:\n", num_winners);
        for (unsigned int i = 0; i < num_winners; i++) {
            printf("%s\n", color_to_string(winners[i]->color));
        }
    }
}

void show_winner(unsigned int num_players, player_t players[MAX_PLAYERS])
{
    if (remaining_players(num_players, players) > 1)
    {
        is_winner(num_players, players);
    }
    else if (remaining_players(num_players, players) == 1)
    {
        player_t *player = &players[0];
        while (player->is_eliminated)
        {
            player = next_player(num_players, player, players);
        }
        printf("%s Is The Winner!\n", color_to_string(player->color));
    }
    else
        printf("GAME OVER , all players lost :(\n");
}

int remaining_players(unsigned num_players, player_t players[MAX_PLAYERS])
{
    int count = 0;
    for (unsigned int i = 0; i < num_players; i++)
    {
        player_t *player = &players[i];
        if (player->is_eliminated == 0)
        {
            count++;
        }
    }
    return count;
}

player_t *get_random_player(int num_players, player_t players[MAX_PLAYERS])
{
    int i = rand() % num_players;
    return &players[i];
}

player_t *next_player(unsigned int num_players, player_t *current_player, player_t players[MAX_PLAYERS])
{
    unsigned int next_player_index = 0;
    for (unsigned int i = 0; i < MAX_PLAYERS; i++)
    {
        if (&players[i] == current_player)
        {
            next_player_index = (i == (num_players - 1)) ? 0 : i + 1;
            break;
        }
    }
    unsigned int start_index = next_player_index;
    do {
        if (players[next_player_index].is_eliminated == 0)
        {
            return &players[next_player_index];  
        }

        next_player_index = (next_player_index == num_players - 1) ? 0 : next_player_index + 1;

    } while (next_player_index != start_index);
    return current_player;
}

int player_wishes()
{
    return rand() % 2;
}

int affordable_buildings(int array_index_affordable_buildings[4], player_t *player, char *action)
{
    int count = 0;
    for (unsigned int i = 0; i < 7; i++)
    {
        if (can_afford(player, get_building_adress(i), action))
        {
            array_index_affordable_buildings[count++] = i;
        }
    }
    return count;
}

void show_players(player_t players[MAX_PLAYERS], int num_players) {
    printf("\n");
    for (int i = 0; i < num_players; i++) {
        player_t *player = &players[i];
        if (player->is_eliminated == 1) continue;
        printf("Player %s%s%s has %d free workers and %d buildings and resources : ", color_start(player->color), color_to_string(player->color), color_stop(), player->num_free_workers, player->num_buildings);
        for (int j = 1; j < NUM_RESOURCES; j++) {
            printf("%s%s%s : %d   ",resource_color_start(j), resource_to_string(j), color_stop(),player->resources[j]);
        }
        printf("\n");
    }
}

void show_workers(player_t players[MAX_PLAYERS], int num_players, int num_workers) {
    printf("\nEvery player has %d workers\n", num_workers);
    for (int i = 0; i < num_players; i++) {
        player_t *player = &players[i];
        printf("Player %s%s%s has :\n", color_start(player->color), color_to_string(player->color), color_stop());
        for(int j = 0; j < num_workers; j++) {
            printf("Worker %d maintenance cost is : ",j);
            for (int k = 1 ; k < NUM_RESOURCES ; k++){
                printf("%s%s%s : %d   ",resource_color_start(k), resource_to_string(k), color_stop(), player->workers[j].maintenance_cost[k]);
            }
            printf("\n");
        }
    }
  printf("\n");
}