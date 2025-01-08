#ifndef GAME_BOARD_H
#define GAME_BOARD_H

#include "color.h"
#include "position.h"
#include "resource.h"
#include "worker.h"
#include "building.h"
#include "player.h"

#define MAX_NAME_LENGTH 50

typedef enum
{
  EMPTY,
  INVALID,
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
  enum resource_t type;
  unsigned int resources[NUM_RESOURCES];
  struct position_t *position;
} mine_t;

typedef struct
{
  cell_t grid[MAX_X][MAX_Y];
  player_t players[MAX_PLAYERS];
  mine_t mines[MAX_POSITIONS/4];
  building_t buildings[MAX_POSITIONS];
  int num_players;
  int num_workers;
  int num_empty_positions;
} board_t;

void init_board(board_t *board);
void init_board_infernal(board_t *board);
void place_mine(board_t *board, struct position_t *position, mine_t *mine);
int valid_mine(board_t *board, struct position_t *position);
void init_mines(board_t *board, mine_t mines[MAX_POSITIONS/4]);
void show_board(board_t *board, player_t players[MAX_PLAYERS]);
void place_worker(board_t *board, struct position_t *position, worker_t *worker);
unsigned int total_resources(struct position_t *position, board_t *board);
void place_employees_optimal(board_t *board, player_t *player);
void place_building(board_t *board, struct position_t *position, building_t *building);
void collect_resources(board_t *board, struct position_t *position, player_t *player, int print);
void activate_buildings(player_t array_players[MAX_PLAYERS], player_t *activating_player, board_t *board, struct position_t *position, int print);
void build_building(building_t array_buildings[MAX_BUILDINGS_PER_PLAYER * MAX_PLAYERS], player_t array_players[MAX_PLAYERS], unsigned int num_players, player_t *player, board_t *board, struct position_t *position, unsigned int *building_index, int print);
int exists_empty_position(board_t *board);
void reset_board(board_t *board, unsigned int num_players, unsigned int num_workers, player_t array_players[MAX_PLAYERS], int print);
int remaining_positions(board_t *board);
int clusters_cost(mine_t mines[MAX_POSITIONS / 4]);
void optimized_init_mines(board_t *board, mine_t mines[MAX_POSITIONS / 4]);
void game_loop(board_t *board, int num_players, int c);

#endif 