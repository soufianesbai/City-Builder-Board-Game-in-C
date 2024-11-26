#ifndef GAME_BOARD_H
#define GAME_BOARD_H
#include"resource.h"
#include "placement.h"
#include "position.h"
#include "player.h"
#include "worker.h"
#include "building.h"

#define MAX_PLAYERS 4

// Structure représentant le plateau de jeu
struct game_board_t
{
   
    struct position_t *grid[MAX_X][MAX_Y];       // Grille de positions
    struct building_t *buildings[MAX_X][MAX_Y]; // Tableau des bâtiments
    struct worker_t *workers[MAX_X][MAX_Y];     // Tableau d'employés
    struct player_t players[MAX_PLAYERS];                 // Joueurs
    int ressources[NUM_RESOURCES][MAX_X][MAX_Y]
};

extern struct game_board_t board;

// Fonction pour créer un plateau de jeu vide
void create_game_board(struct game_board_t *board);
void initialize_resources(struct game_board_t *board);
// Fonction pour placer un bâtiment à une position donnée
int place_building(struct game_board_t *board, struct position_t *pos, struct building_t *building);

// Fonction pour placer un travailleur à une position donnée
int place_worker(struct game_board_t *board, struct position_t *pos, struct worker_t *worker);

// Fonction pour récupérer un travailleur à une position donnée
struct worker_t *get_worker_at(struct game_board_t *board, struct position_t *pos);

#endif // GAME_BOARD_H
