#include <stdio.h>

#include "board.h"

// Fonctoin pour créer le plateau de jeu vide
void create_game_board(struct game_board_t *board)
{
    for (int i = 0; i < MAX_X; i++)
    {
        for (int j = 0; j < MAX_Y; j++)
        {
            board->grid[i][j] = (struct position_t){0};
        }
    }
    for (int i = 0; i < 4; i++)
    {
        board->players[i] = (struct player_t){0};
    }
}

// Fonction pour placer un batiment à une position donnée
int place_building(struct game_board_t *board, struct position_t *pos, struct building_t *building)
{
    if (board->grid[pos->x][pos->y].building.name != NULL)
    {
        return 0; // La position est déjà occupée par un bâtiment
    }
    board->grid[pos->x][pos->y].building = *building; // Placer un batiment
    return 1;                                         // Batiment placé avec succès
}

// Fonction pour placer un employé à une position donnée
int place_worker(struct game_board_t *board, struct position_t *pos, struct worker_t *worker)
{
    if (board->grid[pos->x][pos->y].worker.name != NULL)
    {
        return 0; // La position est déjà occupée par un employé
    }
    board->grid[pos->x][pos->y].worker = *worker; // Placer un employé
    return 1;
}

// Fonction pour récupérer un travailleur à une position donnée
struct worker_t *get_worker_at(struct game_board_t *board, struct position_t *pos)
{
    return &board->grid[pos->x][pos->y].worker; // Retourne le travailleur à la position donnée
}