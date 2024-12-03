#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "board.h"
#include "worker.h"
#include "building.h"
#include "position.h"

// Function to create an empty game board
void create_game_board(struct game_board_t *board)
{
    for (int i = 0; i < MAX_X; i++)
    {
        for (int j = 0; j < MAX_Y; j++)
        {
            board->grid[i][j].type = EMPTY; // Mark the cell as empty
            board->grid[i][j].data = NULL;  // No data associated
            board->grid[i][j].position = POS(i, j);
        }
    }
}

// Function to place a building in a position in the board
int place_building(struct game_board_t *board, struct position_t *position, struct building_t *building)
{
    if (!is_valid_position(position))
        return 0;

    // Verify that the position isn't already occupied with something other than a building
    if (board->grid[PX(position)][PY(position)].type != EMPTY && board->grid[PX(position)][PY(position)].type != BUILDING)
    {
        return 0; // The position is already occupied by a building
    }
    // Place the building in the board and mark the position as occupied by a building
    board->grid[PX(position)][PY(position)].type = BUILDING;
    board->grid[PX(position)][PY(position)].data = building; // Place a building
    return 1;                                                // Building placed successfully
}

// Function to place a worker in a position in the board
int place_worker(struct game_board_t *board, struct position_t *position, struct worker_t *worker)
{
    if (!is_valid_position(position))
        return 0;

    // Verify that the position isn't already occupied with something other than a worker
    if (board->grid[PX(position)][PY(position)].type != EMPTY && board->grid[PX(position)][PY(position)].type != WORKER)
    {
        return 0; // The position is already occupied by a worker
    }
    // Place the worker in the board and mark the position as occupied by a worker
    board->grid[PX(position)][PY(position)].type = WORKER;
    board->grid[PX(position)][PY(position)].data = worker; // Place a worker
    return 1;
}

// Function to place a mine in a position in the board

int place_mine(struct game_board_t *board, struct position_t *position, struct mine_t *mine)
{
    if (!is_valid_position(position))
        return 0;

    if (board->grid[PX(position)][PY(position)].type != EMPTY && board->grid[PX(position)][PY(position)].type != MINE)
    {
        return 0;
    }

    board->grid[PX(position)][PY(position)].type = MINE;
    board->grid[PX(position)][PY(position)].data = mine;
    return 1;
}