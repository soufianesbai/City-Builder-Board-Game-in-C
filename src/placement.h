#ifndef PLACEMENT_H
#define PLACEMENT_H

#include "worker.h"
#include "position.h"
#include "resource.h"
#include "board.h"
#include "building.h"
#include "position.h"

extern struct game_board_t board;

// Fonction pour calculer la somme des ressources à une position donnée
unsigned int total_resources(struct position_t *position);

// Fonction pour trouver les positions optimales pour placer les employés
void place_employees_optimal(struct game_board_t *board, struct worker_t *workers[], unsigned int worker_count);

#endif // PLACEMENT_H