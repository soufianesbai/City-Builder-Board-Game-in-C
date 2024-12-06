#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "board.h"
#include "worker.h"
#include "building.h"
#include "position.h"
#include "resource.h"
#include "color.h"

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

void initialize_mines(struct game_board_t *board, unsigned int seed)
{
    srand(seed);

    int num_mines = (MAX_X * MAX_Y) / 4;
    int mines_placed = 0;

    enum resource_t mine_types[] = {CORN, STONE, FISH, WOOD};
    int mine_type_index = 0;

    while (mines_placed < num_mines)
    {
        for (int i = 0; i < MAX_X; i++)
        {
            for (int j = 0; j < MAX_Y; j++)
            {
                struct position_t *position = POS(i, j);
                if (board->grid[i][j].type == EMPTY)
                {
                    struct mine_t mine;
                    mine.resources[mine_type_index] = rand() % 50;

                    mine.type = mine_types[mine_type_index];

                    place_mine(board, position, &mine);
                    mines_placed++;
                    mine_type_index = (mine_type_index + 1) % 4;

                    if (mines_placed == num_mines)
                    {
                        return;
                    }
                }
            }
        }
    }
}

// Fonction qui renvoie une liste de voisins vides
struct empty_neighbors_position_t get_empty_neighbours(struct game_board_t *board, struct position_t *position)
{
    int directions[8][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}, {-1, -1}, {1, 1}, {-1, 1}, {1, -1}};
    struct empty_neighbors_position_t empty_neighbours = {{0}, 0}; // Initialise la liste des voisins vides avec 0 voisins

    // Parcourir les 8 directions
    for (int i = 0; i < 8; i++)
    {
        int nx = PX(position) + directions[i][0];
        int ny = PY(position) + directions[i][1];

        // Vérifier si la position est valide (dans les limites du plateau)
        if (nx >= 0 && nx < MAX_X && ny >= 0 && ny < MAX_Y)
        {
            // Si la case voisine est vide
            if (board->grid[nx][ny].type == EMPTY)
            {
                empty_neighbours.positions[empty_neighbours.count] = POS(nx, ny); // Ajouter la position vide
                empty_neighbours.count++;                                         // Incrémenter le compteur de voisins vides
            }
        }
    }
    return empty_neighbours; // Retourner la liste des voisins vides
}
