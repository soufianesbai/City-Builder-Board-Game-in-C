#include <stdio.h>
#include <stdlib.h>
#include "board.h"
#include "worker.h"
#include "building.h"
#include "position.h"
#include <time.h>
struct game_board_t board;

// Fonctoin pour créer le plateau de jeu vide
void create_game_board(struct game_board_t *board)
{
    for (int i = 0; i < MAX_X; i++)
    {
        for (int j = 0; j < MAX_Y; j++)
        {
            board->grid[i][j] = make_position(i, j);
            board->buildings[i][j] = NULL; // Aucun bâtiment au départ
            board->workers[i][j] = NULL;   // Aucun employé au départ
        }
    }

    // Initialisation des joueurs
    for (int i = 0; i < 4; i++)
    {
        board->players[i] = (struct player_t){0};
    }
}
/*
void initialize_resources(struct game_board_t *board)
{
    srand(time(NULL)); // Initialisation de la graine aléatoire

    // Initialiser les ressources pour chaque position
    for (int x = 0; x < MAX_X; x++)
    {
        for (int y = 0; y < MAX_Y; y++)
        {
            // Initialiser chaque ressource à une valeur aléatoire
            for (int i = 0; i < NUM_RESOURCES; i++)
            {
                board->resources[x][y][i] = rand() % 3; // Exemple : entre 0 et 2 unités de chaque ressource
            }
        }
    }
    } */

// Fonction pour placer un batiment à une position donnée
int place_building(struct game_board_t *board, struct position_t *pos, struct building_t *building)
{
    if (board->buildings[position_x(pos)][position_y(pos)] != NULL)
    {
        return 0; // La position est déjà occupée par un bâtiment
    }
    board->buildings[position_x(pos)][position_y(pos)] = building; // Placer un batiment
    return 1;                                                      // Batiment placé avec succès
}

// Fonction pour placer un employé à une position donnée
int place_worker(struct game_board_t *board, struct position_t *pos, struct worker_t *worker)
{
    if (board->workers[position_x(pos)][position_y(pos)] != NULL)
    {
        return 0; // La position est déjà occupée par un employé
    }
    board->workers[position_x(pos)][position_y(pos)] = worker; // Placer un employé
    return 1;
}

// Fonction pour récupérer un employé à une position donnée
struct worker_t *get_worker_at(struct game_board_t *board, struct position_t *pos)
{
    // Vérifier si un employé existe à la position
    if (board->workers[position_x(pos)][position_y(pos)] != NULL)
    {
        return board->workers[position_x(pos)][position_y(pos)]; // Retourne léemployé à la position donnée
    }
    return NULL; // Aucun employé trouvé à cette position
}
