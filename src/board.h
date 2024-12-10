#ifndef GAME_BOARD_H
#define GAME_BOARD_H

#include "position.h"
#include "resource.h"
#include "player.h"

#define MAX_PLAYERS 4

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
  int resources[NUM_RESOURCES];
  struct position_t *position;
} mine_t;

typedef struct
{
  struct position_t *positions[MAX_X * MAX_Y];
  int count;
} empty_neighbors_position_t;

void init_board(board_t *board);
void init_players(player_t *players[MAX_PLAYERS], unsigned int num_players, unsigned int num_workers);
void init_worker(worker_t *worker, char *name, unsigned int maintenance_cost[NUM_RESOURCES], struct position_t *position);
void init_mines(board_t *board);
void place_worker(board_t *board, struct position_t *position, worker_t *worker);
unsigned int total_resources(struct position_t *position, board_t *board);
void place_employees_optimal(board_t *board, player_t *player);
void place_mine(board_t *board, struct position_t *position, mine_t *mine);
void place_building(board_t *board, struct position_t *position, building_t *building);
void print_building_info(building_t *building);
empty_neighbors_position_t get_empty_neighbours(board_t *board, struct position_t *position);
void show_board(cell_t board[MAX_X][MAX_Y]);
void collect_resources(board_t *board, struct position_t *position, player_t *player);
void activate_buildings(player_t *activating_player, board_t *board);
void build_building(player_t *player, board_t *board);
void affordable_buildings(building_t *array_affordable_buildings[4], player_t *player, char *action);
int buy_building(player_t *player, unsigned int cost[NUM_RESOURCES]);
int add_building(player_t *player, building_t *building);
int exists_empty_position(board_t *board);
int player_wishes();
player_t *get_random_player(player_t players[MAX_PLAYERS], int num_players);
player_t *next_player(player_t players[MAX_PLAYERS], int num_players, player_t *current_player);
void eliminate_player(player_t *player);
int remaining_players(player_t *players[MAX_PLAYERS], unsigned num_players);
void show_winner(player_t *players[MAX_PLAYERS], unsigned int num_players);
void game_loop(board_t *board, player_t *players[MAX_PLAYERS], int num_players);

#endif // GAME_BOARD_H