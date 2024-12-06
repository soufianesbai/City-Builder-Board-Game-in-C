#ifndef PLACEMENT_H
#define PLACEMENT_H

#include "worker.h"
#include "position.h"
#include "resource.h"
#include "board.h"
#include "building.h"
#include "position.h"

struct cell_t *get_cell_at_position(struct position_t *position, struct game_board_t *board);
unsigned int total_resources(struct position_t *position, struct game_board_t *board);
void place_employees_optimal(struct game_board_t *board, struct worker_t *worker);

#endif // PLACEMENT_H