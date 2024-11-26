#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "resource.h"
#include "worker.h"
#include "position.h"
#include "building.h"
#include "board.h"
#include "positions.h"

// Fonction pour calculer la somme des ressources à une position donnée
unsigned int total_resources(struct position_t *p)
{
    if (!is_valid_position(p))
    {
        return 0;
    }

    unsigned int resources[NUM_RESOURCES] = {0};

    // Récupérer les resources disponibles à la position
    get_wood(position_x(p), &resources[CORN]);
    get_fish(position_y(p), &resources[FISH]);
    get_wood(position_x(p), &resources[WOOD]);
    get_stone(position_y(p), &resources[STONE]);
    get_gold(position_y(p), &resources[GOLD]);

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
    unsigned int best_total = 0;
    struct position_t *best_positions[MAX_WORKERS_PER_PLAYER];

    // Trouver les meilleurs positions pour les employés en maximisant les ressources
    for (int i = 0; i < MAX_X; i++)
    {
        for (int j = 0; j < MAX_Y; j++)
        {
            struct position_t *p = board->grid[i][j];

            // Ignorer les positions déjà occupées par des bâtiments ou des employés
            if (board->workers[i][j] != NULL || board->buildings[i][j] != NULL)
            {
                continue;
            }

            unsigned int total = total_resources(p);

            // Maximiser le total des ressources
            if (total > best_total)
            {
                best_total = total;
                best_positions[worker_count] = p;
                worker_count++;

                // Vérifier que le nombre d'employés ne dépasse pas la limite
                if (worker_count >= MAX_WORKERS_PER_PLAYER)
                {
                    break;
                }
            }
        }
    }

    // Placer les employés aux meilleures positions
    for (unsigned int i = 0; i < worker_count; i++)
    {
        if (best_positions[i] != NULL)
        {
            place_worker(board, best_positions[i], workers[i]); // Placer l'employé à la position
        }
    }
}
