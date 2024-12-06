#ifndef GAME_BOARD_H
#define GAME_BOARD_H
#define num_players 3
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

// Fonction pour créer un plateau de jeu vide
void create_game_board(struct game_board_t *board);
// Fonction pour placer un bâtiment à une position donnée
int place_building(struct game_board_t *board, struct position_t *position, struct building_t *building);

// Fonction pour placer un travailleur à une position donnée
int place_worker(struct game_board_t *board, struct position_t *position, struct worker_t *worker);

int place_mine(struct game_board_t *board, struct position_t *position, struct mine_t *mine);

void initialize_mines(struct game_board_t *board, unsigned int seed);

// Fonction qui renvoie une liste de pointeurs vers les positions des voisins vides

struct empty_neighbors_position_t get_empty_neighbours(struct game_board_t *board, struct position_t *position);
struct player_t get_random_player(struct player_t players[num_players]);
#endif // GAME_BOARD_H
