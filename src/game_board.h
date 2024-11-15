#ifndef GAME_BOARD_H
#define GAME_BOARD_H

#include "position.h"
#include "player.h"

#define MAX_PLAYERS 4

// Structure représentant le plateau de jeu
struct game_board_t
{
    struct position_t grid[MAX_X][MAX_Y]; // Grille 2D du plateau de jeu
    struct player_t players[MAX_PLAYERS]; // Tableau des joueurs
};

// Fonction pour créer un plateau de jeu vide
void create_game_board(struct game_board_t *board);

// Fonction pour placer un bâtiment à une position donnée
int place_building(struct game_board_t *board, struct player_t *player, struct position_t *pos, struct building_t *building);

// Fonction pour placer un travailleur à une position donnée
int place_worker(struct game_board_t *board, struct position_t *pos, struct worker_t *worker);

// Fonction pour récupérer un bâtiment à une position donnée
struct building_t *get_building_at(struct game_board_t *board, struct position_t *pos);

// Fonction pour récupérer un travailleur à une position donnée
struct worker_t *get_worker_at(struct game_board_t *board, struct position_t *pos);

#endif // GAME_BOARD_H
