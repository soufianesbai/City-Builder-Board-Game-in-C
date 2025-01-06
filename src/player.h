#ifndef PLAYER_H
#define PLAYER_H

#include "color.h"
#include "position.h"
#include "resource.h"
#include "worker.h"
#include "building.h"

#define MAX_BUILDINGS_PER_PLAYER 7
#define MAX_WORKERS_PER_PLAYER 6
#define MAX_PLAYERS 4
#define MAX_NAME_LENGTH 50

typedef struct
{
  enum color_t color;                        
  unsigned int resources[NUM_RESOURCES];                 
  worker_t workers[MAX_WORKERS_PER_PLAYER];       
  building_t *buildings[MAX_BUILDINGS_PER_PLAYER];
  unsigned int num_free_workers;                                                
  unsigned int num_buildings;
  unsigned int is_eliminated;
  unsigned int player_index;
} player_t;

void init_players(unsigned int num_players,unsigned int num_workers, player_t players[MAX_PLAYERS]);
int can_afford(player_t *player, building_t *building, char *action); 
void is_winner(unsigned int num_players, player_t players[MAX_PLAYERS]);
void show_winner(unsigned int num_players, player_t players[MAX_PLAYERS]);
int remaining_players(unsigned num_players, player_t players[MAX_PLAYERS]);
player_t *get_random_player(int num_players, player_t players[MAX_PLAYERS]);
player_t *next_player(unsigned int num_players, player_t *current_player, player_t players[MAX_PLAYERS]);
int player_wishes();
int affordable_buildings(int array_index_affordable_buildings[4], player_t *player, char *action);
void show_players(player_t players[MAX_PLAYERS], int num_players);
void show_workers(player_t players[MAX_PLAYERS], int num_players, int num_workers);

#endif 