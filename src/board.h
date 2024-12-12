#ifndef GAME_BOARD_H
#define GAME_BOARD_H

#include "color.h"
#include "position.h"
#include "resource.h"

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
  worker_t workers[MAX_WORKERS_PER_PLAYER];
  building_t *buildings[MAX_BUILDINGS_PER_PLAYER];
  unsigned int num_free_workers;
  unsigned int num_buildings;
  unsigned int is_eliminated;
  unsigned int player_index;
} player_t;

typedef enum
{
  EMPTY,
  BUILDING,
  WORKER,
  MINE,
} cell_type;

typedef struct
{
  cell_type type;
  void *data;
  struct position_t *position;
} cell_t;

typedef struct
{
  cell_t grid[MAX_X][MAX_Y];
} board_t;

typedef struct
{
  enum resource_t type;
  unsigned int resources[NUM_RESOURCES];
  struct position_t *position;
} mine_t;

typedef struct
{
  struct position_t *positions[MAX_X * MAX_Y];
  int count;
} empty_neighbors_position_t;

void update_resources(player_t *player, unsigned int change[NUM_RESOURCES]);
int can_afford(player_t *player, building_t *building, char *action);
void print_resources(player_t *player);
void init_board(board_t *board);
void init_players(unsigned int num_players, unsigned int num_workers);
void init_workers(unsigned int num_players, unsigned int num_workers);
void init_mines(board_t *board);
void place_worker(board_t *board, struct position_t *position, worker_t *worker);
unsigned int total_resources(struct position_t *position, board_t *board);
void place_employees_optimal(board_t *board, player_t *player);
void place_mine(board_t *board, struct position_t *position, mine_t *mine);
void place_building(board_t *board, struct position_t *position, building_t *building);
void print_building_info(building_t *building);
empty_neighbors_position_t get_empty_neighbours(board_t *board, struct position_t *position);
void show_board(board_t *board);
void collect_resources(board_t *board, struct position_t *position, player_t *player);
void activate_buildings(player_t *activating_player, board_t *board, struct position_t *position);
void build_building(unsigned int num_players, player_t *player, board_t *board, struct position_t *position);
int affordable_buildings(int array_index_affordable_buildings[4], player_t *player, char *action);
int exists_empty_position(board_t *board);
int player_wishes();
player_t *get_random_player(int num_players);
player_t *next_player(int num_players, player_t *current_player);
void eliminate_player(player_t *player);
int remaining_players(unsigned num_players);
void show_winner(unsigned int num_players);
void game_loop(board_t *board, int num_players);

#endif // GAME_BOARD_H