#ifndef PLAYER_H
#define PLAYER_H

#include "resource.h"
#include "color.h"

#define MAX_BUILDINGS_PER_PLAYER 7
#define MAX_WORKERS_PER_PLAYER 6
#define MAX_NAME_LENGTH 50
#define MAX_PLAYERS 4

typedef struct
{
  char name[MAX_NAME_LENGTH];
  unsigned int maintenance_cost[NUM_RESOURCES];
  struct position_t *position;
} worker_t;

typedef struct
{
  char name[MAX_NAME_LENGTH];
  unsigned int value[NUM_RESOURCES];
  unsigned int earns[NUM_RESOURCES];
  unsigned int costs[NUM_RESOURCES];
  unsigned int supplies[NUM_RESOURCES];
  struct position_t *position;
  unsigned int owner_index;
} building_t;

typedef struct
{
  char name[MAX_NAME_LENGTH];
  enum color_t color;
  unsigned int resources[NUM_RESOURCES];
  worker_t *workers[MAX_WORKERS_PER_PLAYER];
  building_t *buildings[MAX_BUILDINGS_PER_PLAYER];
  unsigned int num_free_workers;
  unsigned int num_buildings;
  unsigned int is_eliminated;
} player_t;

void init_player(player_t *player, const char *name, unsigned int num_workers);
void update_resources(player_t *player, unsigned int change[NUM_RESOURCES]);
int can_afford(player_t *player, building_t *building, char *action);
void print_resources(player_t *player);

#endif // PLAYER_H
