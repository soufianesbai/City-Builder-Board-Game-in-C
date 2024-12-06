#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "resource.h"
#include "worker.h"
#include "position.h"
#include "building.h"
#include "board.h"
#include "position.h"

struct cell_t *get_cell_at_position(struct position_t *position, struct game_board_t *board)
{
    if (position == NULL || !is_valid_position(position))
    {
        return NULL;
    }
    unsigned int x = PX(position);
    unsigned int y = PY(position);
    return &board->grid[x][y];
}

// Fonction pour calculer la somme des ressources à une position donnée
unsigned int total_resources(struct position_t *position, struct game_board_t *board)
{
    if (!is_valid_position(position))
    {
        return 0;
    }

    struct position_t *neighbors[MAX_NEIGHBORS];
    memset(neighbors, 0, sizeof(neighbors));
    list_neighbors(position, neighbors);

    unsigned int total = 0;
    for (int i = 0; neighbors[i] != NULL, i < MAX_NEIGHBORS; i++)
    {
        struct position_t *neighbor = neighbors[i];
        struct cell_t *cell = get_cell_at_position(neighbor, board);
        if (cell != NULL && cell->type == MINE)
        {
            struct mine_t *mine = (struct mine_t *)cell->data;
            total += mine->resources[WOOD] + mine->resources[FISH] + mine->resources[STONE] + mine->resources[CORN];
        }
    }
    return total;
}

// Fonction pour trouver les positions optimales pour placer les employés
void place_employees_optimal(struct game_board_t *board, struct worker_t *worker)
{
    if (board == NULL || worker == NULL)
        return;

    unsigned int best_total = 0;
    struct position_t *best_position = NULL;

    // Trouver les meilleurs positions pour les employés en maximisant les ressources
    for (int i = 0; i < MAX_X; i++)
    {
        for (int j = 0; j < MAX_Y; j++)
        {
            struct position_t *position = POS(i, j);

            // Ignorer les positions déjà occupées par des bâtiments ou des employés
            if (board->grid[i][j].type != EMPTY)
            {
                continue;
            }

            unsigned int total = total_resources(position, board);
            // Maximiser le total des ressources
            if (total > best_total)
            {
                best_total = total;
                best_position = position;
            }
        }
    }

    if (best_position != NULL)
    {
        place_worker(board, best_position, worker);
        printf("Worker has been placed successfully at position (%d, %d)!\n", PX(best_position), PY(best_position));
    }
    else
    {
        printf("No optimal position found for the worker.\n");
    }
}
