#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "resource.h"
#include "worker.h"
#include "position.h"
#include "building.h"
#include "board.h"
#include "position.h"

// Fonction pour calculer la somme des ressources à une position donnée
unsigned int total_resources(struct position_t *position)
{
    if (!is_valid_position(position))
    {
        return 0;
    }

    unsigned int resources[NUM_RESOURCES] = {0};

    // Récupérer les resources disponibles à la position
    get_wood(position_x(position), &resources[CORN]);
    get_fish(position_y(position), &resources[FISH]);
    get_wood(position_x(position), &resources[WOOD]);
    get_stone(position_y(position), &resources[STONE]);
    get_gold(position_y(position), &resources[GOLD]);

    unsigned int total = 0;
    for (int i = 0; i < NUM_RESOURCES; i++)
    {
        total += resources[i]; // Additionner toutes les ressources
    }
    return total;
}

// Fonction pour trouver les positions optimales pour placer les employés
void place_employees_optimal(struct game_board_t *board, struct worker_t *workers[], unsigned int worker_count)
{
    if (board == NULL || workers == NULL || worker_count == 0)
        return;

    unsigned int best_total = 0;
    struct position_t *best_positions[MAX_WORKERS_PER_PLAYER];
    unsigned int placed_workers = 0;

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

            unsigned int total = total_resources(position);

            // Maximiser le total des ressources
            if (total > best_total)
            {
                best_total = total;
                best_positions[worker_count] = board->grid[i][j].position;
                worker_count++;

                // Vérifier que le nombre d'employés ne dépasse pas la limite
                if (placed_workers >= worker_count)
                {
                    break;
                }
            }
        }
    }

    // Placer les employés aux meilleures positions
    for (unsigned int i = 0; i < placed_workers; i++)
    {
        if (best_positions[i] != NULL)
        {
            place_worker(board, best_positions[i], workers[i]); // Placer l'employé à la position
        }
    }
}
