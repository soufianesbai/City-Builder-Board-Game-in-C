#ifndef GAME_BOARD_H
#define GAME_BOARD_H

#include "resource.h"
#include "placement.h"
#include "position.h"
#include "player.h"
#include "worker.h"
#include "building.h"

#define MAX_PLAYERS 4

typedef enum
{
  EMPTY,
  BUILDING,
  WORKER,
  MINE,
} cell_type;

struct cell_t
{
  cell_type type;
  void *data;                  // Pointeur vers une structure contenant des données spécifiques (par exemple, un bâtiment ou une mine)
  struct position_t *position; // Position de la cellule
};

// Structure représentant le plateau de jeu
struct game_board_t
{
  struct cell_t grid[MAX_X][MAX_Y]; // Plateau 2D avec des cases
};

struct mine_t
{
  enum resource_t type;        // Type de la mine
  int resources[4];            // Quantité de ressources présentes dans la mine
  struct position_t *position; // Position de la mine sur le plateau
};

// Structure pour stocker une liste de positions
struct empty_neighbors_position_t
{
  struct position_t *positions[MAX_X * MAX_Y]; // Assumons que le nombre maximum de voisins vides est MAX_X * MAX_Y
  int count;                                   // Nombre de voisins vides trouvés
};

void create_game_board(struct game_board_t *board);
int place_building(struct game_board_t *board, struct position_t *position, struct building_t *building);
int place_worker(struct game_board_t *board, struct position_t *position, struct worker_t *worker);
int place_mine(struct game_board_t *board, struct position_t *position, struct mine_t *mine);
void initialize_mines(struct game_board_t *board, unsigned int seed);
struct empty_neighbors_position_t get_empty_neighbours(struct game_board_t *board, struct position_t *position);
void init_players(struct player_t players[MAX_PLAYERS], unsigned int player_count);
void activate_building(struct building_t *building, struct player_t *activating_player, struct player_t *building_owner);
struct player_t get_random_player(struct player_t players[MAX_PLAYERS]);
#endif // GAME_BOARD_H
int exists_empty_position(struct game_board_t *board);
void find_empty_position(struct game_board_t *board, struct position_t *result) {
    for (int x = 0; x < MAX_X; x++) {
        for (int y = 0; y < MAX_Y; y++) {
            if (board->grid[x][y].type == EMPTY) {
                *result = *make_position(x, y); // Utiliser make_position pour initialiser result
                return;
            }
        }
    }
    *result = *make_position(-1, -1); // Aucun emplacement libre trouvé
}
