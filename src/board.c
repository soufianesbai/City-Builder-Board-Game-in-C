#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "board.h"
#include "worker.h"
#include "building.h"
#include "position.h"
#include "resource.h"
#include "color.h"

#define NUM_ROUNDS 4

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

// Fonction pour afficher le plateau avec les informations demandées
void display_board(struct cell_t board[MAX_X][MAX_Y])
{
    // Affichage des indices de colonnes
    printf("   ");
    for (int x = 0; x < MAX_X; x++)
    {
        printf("%3d ", x);
    }
    printf("\n");

    // Affichage de la grille avec les numéros de ligne et contenu des cellules
    for (int y = 0; y < MAX_Y; y++)
    {
        printf("%3d", y); // Affichage du numéro de ligne

        for (int x = 0; x < MAX_X; x++)
        {
            struct cell_t *cell = &board[x][y];

            // Affichage de la cellule selon son type
            if (cell->type == EMPTY)
            {
                printf("  .  "); // Case vide
            }
            else if (cell->type == MINE)
            {
                struct mine_t *mine = (struct mine_t *)cell->data;
                const char *resource_name;
                const char *resource_color;

                // Choisir la couleur et le nom de la ressource en fonction du type
                switch (mine->type)
                {
                case CORN:
                    resource_name = "CORN";
                    printf("%s%-5s%s", color_start(YELLOW), resource_name, color_stop());

                    break;
                case GOLD:
                    resource_name = "GOLD";
                    printf("%s%-5s%s", color_start(YELLOW), resource_name, color_stop());

                    break;
                case WOOD:
                    resource_name = "WOOD";
                    printf("%s%-5s%s", color_start(YELLOW), resource_name, color_stop());

                    break;
                case STONE:
                    resource_name = "STONE";
                    printf("%s%-5s%s", color_start(YELLOW), resource_name, color_stop());

                    break;
                default:
                    resource_name = "NOTHING";
                    printf("  .  ");
                    break;
                }

                // Afficher la ressource avec sa couleur
                printf("%-5s%s", resource_name, color_stop());
            }
            else if (cell->type == BUILDING)
            {
                struct building_t *building = (struct building_t *)cell->data;
                printf("%-5s%s", building->name, color_stop()); // Affiche le bâtiment avec couleur
            }
        }
        printf("\n");
    }
}

void recuperer_ressources(struct game_board_t *board, struct position_t *position, struct player_t *player)
{
    struct cell_t *cell = &board->grid[PX(position)][PY(position)];
    if (cell->type == MINE)
    {
        int *mine_resources = (int *)cell->data; // Accès aux ressources de la mine
        for (int i = 0; i < NUM_RESOURCES; i++)
        {
            player->resources[i] += mine_resources[i]; // Ajout des ressources à l'inventaire du joueur
        }
        printf("%s a récupéré des ressources à la mine (%d, %d).\n", player->name, PX(position), PY(position));
    }
    else
    {
        printf("Aucune mine à la position (%d, %d).\n", PX(position), PY(position));
    }
}

void play_turns(struct player_t *players, int player_count, struct game_board_t *board)
{
    for (int turn = 0; turn < MAX_TURNS; turn++)
    {
        printf("\nTour %d:\n", turn + 1);
        for (int i = 0; i < player_count; i++)
        {
            // Appel de la fonction qui permet au joueur de jouer son tour
            play_turn(&players[i], board);
        }
    }
}

void play_round(struct player_t *players, int num_players, struct game_board_t *board)
{
    for (int i = 0; i < num_players; i++)
    {
        play_turn(&players[i], board);
    }
}

void init_players(struct player_t players[MAX_PLAYERS], unsigned int player_count)
{
    if (player_count > MAX_PLAYERS)
    {
        printf("Erreur : le nombre de joueurs dépasse la limite (%d).\n", MAX_PLAYERS);
        return;
    }

    int used_colors[MAX_COLORS] = {0};
    for (int i = 0; i < player_count; i++)
    {
        enum color_t color;
        do
        {
            color = rand() % MAX_COLORS;
        } while (used_colors[color]);
        used_colors[color] = 1;

        players[i] = create_player(color_to_string(color));
        printf("%s%s%s\033[0m a été ajouté en tant que joueur %d.\n", color_start(color), color_to_string(color), color_stop(), i + 1);
    }

    printf("Le jeu commence avec %d joueurs.\n", player_count);
}

void activate_neighbor_buildings(struct player_t *activating_player, struct game_board_t *board)
{
    for (int i = 0; i < MAX_WORKERS_PER_PLAYER; i++)
    {
        struct worker_t *worker = &activating_player->placed_workers[i];

        // Vérifier si l'employé est placé sur le plateau
        if (!worker->is_placed)
        {
            continue;
        }

        // Obtenir les positions voisines
        struct position_t neighbors[MAX_NEIGHBORS];
        int neighbor_count = get_neighbors(worker->position, neighbors, board);

        for (int j = 0; j < neighbor_count; j++)
        {
            struct position_t neighbor = neighbors[j];

            // Vérifier s'il y a un bâtiment sur cette position
            struct building_t *building = get_building_at_position(board, neighbor);
            if (building == NULL)
            {
                continue;
            }

            // Obtenir le propriétaire du bâtiment
            struct player_t *building_owner = get_building_owner(board, neighbor);

            // Vérifier si le joueur actif peut activer le bâtiment
            if (can_afford(activating_player, building->costs))
            {
                // Déduction des coûts
                for (int k = 0; k < NUM_RESOURCES; k++)
                {
                    activating_player->resources[k] -= building->costs[k];
                }

                // Ajout des ressources fournies par le bâtiment
                for (int k = 0; k < NUM_RESOURCES; k++)
                {
                    activating_player->resources[k] += building->supplies[k];
                }

                // Transfert des coûts au propriétaire
                for (int k = 0; k < NUM_RESOURCES; k++)
                {
                    building_owner->resources[k] += building->costs[k];
                }

                printf("%s a activé le bâtiment %s appartenant à %s.\n",
                       activating_player->name, building->name, building_owner->name);
            }
            else
            {
                printf("%s n'a pas assez de ressources pour activer le bâtiment %s.\n",
                       activating_player->name, building->name);
            }
        }
    }
}
int exists_empty_position(struct game_board_t *board) {
    for (int x = 0; x < MAX_X; x++) {
        for (int y = 0; y < MAX_Y; y++) {
            if (board->grid[x][y].type == EMPTY) {
                return 1;  // Une position vide existe
            }
        }
    }
    return 0;  // Aucune position vide
}
void find_empty_position(struct game_board_t *board, struct position_t *result) {
    for (int x = 0; x < MAX_X; x++) {
        for (int y = 0; y < MAX_Y; y++) {
            if (board->grid[x][y].type == EMPTY) {
                *result = *make_position(x, y); // Utiliser make_position pour initialiser result
                return;
            }
        }
    }
    *result = *make_position(-1, -1); // Aucun emplacement libre trouvé
}
