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
  void *data; // Pointeur vers une structure contenant des données spécifiques (par exemple, un bâtiment ou une mine)
};

// Structure représentant le plateau de jeu
struct game_board_t
{
  struct cell_t grid[MAX_X][MAX_Y]; // Plateau 2D avec des cases
};

struct mine_t
{
  char type;                    // Type de la mine (par exemple, 'w' pour blé, 'f' pour forêt)
  int resources[NUM_RESOURCES]; // Quantité de ressources présentes dans la mine
  struct position_t *position;  // Position de la mine sur le plateau
};

// Fonction pour créer un plateau de jeu vide
void create_game_board(struct game_board_t *board);
void initialize_resources(struct game_board_t *board);
// Fonction pour placer un bâtiment à une position donnée
int place_building(struct game_board_t *board, struct position_t *position, struct building_t *building);

// Fonction pour placer un travailleur à une position donnée
int place_worker(struct game_board_t *board, struct position_t *position, struct worker_t *worker);

// Fonction pour récupérer un travailleur à une position donnée
struct worker_t *get_worker_at(struct game_board_t *board, struct position_t *position);

void place_mine(struct game_board_t *board, struct position_t *position, struct mine_t *mine);

#endif // GAME_BOARD_H
