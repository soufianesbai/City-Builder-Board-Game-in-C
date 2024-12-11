#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "color.h"
#include "position.h"
#include "resource.h"
#include "board.h"

#define NUM_ROUNDS 4
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#define MIN(a, b) (((a) < (b)) ? (a) : (b))

static building_t buildings[4] = {
    {"Farm", {0, 0, 0, 1, 0, 0}, {0, 0, 0, 0, 0, 3}, {0, 0, 0, 0, 0, 1}, {0, 1, 0, 0, 0, 0}, NULL, -1},
    {"Sawmill", {0, 0, 0, 2, 0, 0}, {0, 0, 0, 0, 0, 4}, {0, 0, 0, 0, 0, 1}, {0, 0, 0, 3, 0, 0}, NULL, -1},
    {"Pontoon", {0, 0, 0, 3, 0, 0}, {0, 0, 0, 0, 0, 5}, {0, 0, 0, 0, 0, 1}, {0, 0, 2, 0, 0, 0}, NULL, -1},
    {"Quarry", {0, 0, 0, 3, 0, 0}, {0, 0, 0, 0, 0, 5}, {0, 0, 0, 0, 0, 2}, {0, 0, 0, 0, 2, 0}, NULL, -1}
};

static player_t array_players[MAX_PLAYERS];
static player_t *players_pointers[MAX_PLAYERS];  

void update_resources(player_t *player, unsigned int change[NUM_RESOURCES])
{
    unsigned int new_resources[NUM_RESOURCES];

    resource_add(player->resources, change, new_resources);

    if (resource_le_than(new_resources, player->resources) == 0)
    {
        for (int i = 0; i < NUM_RESOURCES; i++)
        {
            player->resources[i] = new_resources[i];
        }
    }
}

int can_afford(player_t *player, building_t *building, char *action)
{
    if (strcmp(action, "activate") == 0)
    {
        return (resource_le_than(building->costs, player->resources)) && (player->num_buildings < MAX_BUILDINGS_PER_PLAYER);
    }
    else if (strcmp(action, "build") == 0)
    {
        return (resource_le_than(building->value, player->resources)) && (player->num_buildings < MAX_BUILDINGS_PER_PLAYER);
    }
    return 0;
}

void print_resources(player_t *player)
{
    printf("Ressources du joueur %s : ", player->name);
    for (int i = 0; i < NUM_RESOURCES; i++)
    {
        printf("%u ", player->resources[i]);
    }
    printf("\n");
}

void init_board(board_t *board)
{
    for (int i = 0; i < MAX_X; i++)
    {
        for (int j = 0; j < MAX_Y; j++)
        {
            board->grid[i][j].type = EMPTY;
            board->grid[i][j].data = NULL;
            board->grid[i][j].position = POS(i, j);
        }
    }
}

void init_players(unsigned int num_players,unsigned int num_workers) {
    if (num_players > MAX_PLAYERS)
    {
        printf("Erreur : le nombre de joueurs dépasse la limite (%d).\n", MAX_PLAYERS);
        return;
    }
    
    int used_colors[MAX_COLORS] = {0};
    for (unsigned int i = 0; i < num_players; i++)
    {
        players_pointers[i] = &array_players[i];
        if (players_pointers[i] == NULL) {
            printf("Erreur : le pointeur du joueur %d est invalide.\n", i);
            break;
        }

        enum color_t color;
        do
        {
            color = rand() % MAX_COLORS;
        } while (used_colors[color]);
        used_colors[color] = 1;
        strcpy(array_players[i].name, color_to_string(color));
        array_players[i].color = color;
    }

    for (unsigned int i = 0; i < num_players; i++) {
        if (players_pointers[i] == NULL) {
            printf("Erreur : le pointeur du joueur %d est invalide.\n", i);
            continue;
        }

        for (int j = 0; j < NUM_RESOURCES; j++) {
        array_players[i].resources[j] = 0;
        }
        for (int j = 0; j < MAX_WORKERS_PER_PLAYER; j++) {
            memset(&players_pointers[i]->workers[j], 0, sizeof(worker_t));
        }

        for (int j = 0; j < MAX_BUILDINGS_PER_PLAYER; j++) {
            players_pointers[i]->buildings[j] = NULL;
        }

    array_players[i].num_free_workers = num_workers;
    array_players[i].num_buildings = 0;
    array_players[i].is_eliminated = 0;
    array_players[i].player_index = i;
    }
}

void init_workers(int num_players, int num_workers)
{
    for (int i = 0; i < num_players; i++) {
        player_t *player = &array_players[i];
        for (int j = 0; j < num_workers; j++) {
            worker_t *worker = &player->workers[j];
            int available_space = MAX_NAME_LENGTH - strlen("worker_") - 10;  
            char temp_name[MAX_NAME_LENGTH];
            snprintf(temp_name, MAX_NAME_LENGTH, "worker_%.*s_%d", available_space, player->name, j);
            strncpy(worker->name, temp_name, MAX_NAME_LENGTH);
            //snprintf(worker->name, MAX_NAME_LENGTH, "worker_%.*s_%d", available_space, player->name, j); 
            int init_worker_resources = rand() % NUM_RESOURCES;
            memset(worker->maintenance_cost, 0, sizeof(worker->maintenance_cost));
            worker->maintenance_cost[init_worker_resources] = 1;
        }
    }
}

void init_mines(board_t *board)
{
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
                    mine_t mine;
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

void place_worker(board_t *board, struct position_t *position, worker_t *worker)
{
    if (!is_valid_position(position))
        return;

    if (board->grid[PX(position)][PY(position)].type != EMPTY && board->grid[PX(position)][PY(position)].type != WORKER)
    {
        return ;
    }
    board->grid[PX(position)][PY(position)].type = WORKER;
    board->grid[PX(position)][PY(position)].data = worker;
}

unsigned int total_resources(struct position_t *position, board_t *board)
{
    if (!is_valid_position(position))
    {
        return 0;
    }

    struct position_t *neighbors[MAX_NEIGHBORS];
    list_neighbors(position, neighbors);

    unsigned int total = 0;
    for (int i = 0; neighbors[i] != NULL; i++)
    {
        struct position_t *neighbor = neighbors[i];
        cell_t *cell = &board->grid[PX(neighbor)][PY(neighbor)];
        if (cell != NULL && cell->type == MINE)
        {
            mine_t *mine = (mine_t *)cell->data;
            total += mine->resources[WOOD] + mine->resources[FISH] + mine->resources[STONE] + mine->resources[CORN];
        }
    }
    return total;
}

void place_employees_optimal(board_t *board, player_t *player)
{
    if (board == NULL || player->num_free_workers == 0)
        return;

    unsigned int best_total = 0;
    struct position_t *best_position = NULL;

    for (int i = 0; i < MAX_X; i++)
    {
        for (int j = 0; j < MAX_Y; j++)
        {
            struct position_t *position = POS(i, j);

            if (board->grid[i][j].type != EMPTY)
            {
                continue;
            }

            unsigned int total = total_resources(position, board);
            if (total > best_total)
            {
                best_total = total;
                best_position = position;
            }
        }
    }

    if (best_position != NULL)
    {
        place_worker(board, best_position, &player->workers[player->num_free_workers--]);
        printf("Worker has been placed successfully at position (%d, %d)!\n", PX(best_position), PY(best_position));
    }
    else
    {
        printf("No position found for the worker.\n");
    }
}

void place_mine(board_t *board, struct position_t *position, mine_t *mine)
{
    if (!is_valid_position(position))
        return;

    if (board->grid[PX(position)][PY(position)].type != EMPTY && board->grid[PX(position)][PY(position)].type != MINE)
    {
        return;
    }

    board->grid[PX(position)][PY(position)].type = MINE;
    board->grid[PX(position)][PY(position)].data = mine;
}

void place_building(board_t *board, struct position_t *position, building_t *building)
{
    if (!is_valid_position(position))
        return;

    if (board->grid[PX(position)][PY(position)].type != EMPTY && board->grid[PX(position)][PY(position)].type != BUILDING)
    {
        return;
    }
    board->grid[PX(position)][PY(position)].type = BUILDING;
    board->grid[PX(position)][PY(position)].data = building;
}

void print_building_info(building_t *building)
{
    printf("Nom du bâtiment: %s\n", building->name);

    printf("Valeur d'achat:\n");
    for (int i = 1; i < NUM_RESOURCES; i++)
    {
        printf("  %s: %u\n", resource_to_string(i), building->value[i]);
    }

    printf("Ressources générées par le bâtiment:\n");
    for (int i = 1; i < NUM_RESOURCES; i++)
    {
        printf("  %s: %u\n", resource_to_string(i), building->earns[i]);
    }

    printf("Coûts de construction:\n");
    for (int i = 1; i < NUM_RESOURCES; i++)
    {
        printf("  %s: %u\n", resource_to_string(i), building->costs[i]);
    }

    printf("Production du bâtiment:\n");
    for (int i = 1; i < NUM_RESOURCES; i++)
    {
        printf("  %s: %u\n", resource_to_string(i), building->supplies[i]);
    }
    printf("Position: (%u, %u)\n", position_x(building->position), position_y(building->position));
}

empty_neighbors_position_t get_empty_neighbours(board_t *board, struct position_t *position)
{
    int directions[8][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}, {-1, -1}, {1, 1}, {-1, 1}, {1, -1}};
    empty_neighbors_position_t empty_neighbours = {{0}, 0};

    for (int i = 0; i < 8; i++)
    {
        int nx = PX(position) + directions[i][0];
        int ny = PY(position) + directions[i][1];

        if (nx >= 0 && nx < MAX_X && ny >= 0 && ny < MAX_Y)
        {
            if (board->grid[nx][ny].type == EMPTY)
            {
                empty_neighbours.positions[empty_neighbours.count] = POS(nx, ny); 
                empty_neighbours.count++;                                         
            }
        }
    }
    return empty_neighbours;
}

void show_board(board_t *board)
{
    for (int y = MAX_Y - 1; y >= 0; y--) {
        printf("\n\n");
        printf("  %d", y);

        for (int x = 0; x < MAX_X; x++) {
            cell_t *cell = &board->grid[x][y];
            
            if (cell->type == MINE) {
                mine_t *mine = (mine_t *)cell->data;
                const char *resource_name;
                enum color_t col = YELLOW; 

                switch (mine->type) {
                    case CORN:
                        resource_name = "CORN";
                        col = YELLOW;
                        break;
                    case GOLD:
                        resource_name = "GOLD";
                        col = YELLOW;
                        break;
                    case WOOD:
                        resource_name = "WOOD";
                        col = YELLOW;
                        break;
                    case STONE:
                        resource_name = "STONE";
                        col = YELLOW;
                        break;
                    default:
                        resource_name = "NOTHING";
                        col = WHITE;
                        break;
                }

                printf("\t%s%-5s%s", color_start(col), resource_name, color_stop());
            } 
            else if (cell->type == EMPTY) {
                printf("\t%s%-5s%s", color_start(WHITE), ".", color_stop());
            } 
            else if (cell->type == BUILDING) {
                building_t *building = (building_t *)cell->data;
                printf("\t%s%-5s%s", color_start(WHITE), building->name, color_stop());
            }
        }
        printf("\n");
    }

    printf("\n\n");
    for (int x = 0; x < MAX_X; x++) {
        printf("\t%d", x);
    }
    printf("\n\n");
}


/*
void show_board(board_t *board)
{
    printf("   ");
    for (int x = 0; x < MAX_X; x++)
    {
        printf("%3d ", x);
    }
    printf("\n");

    for (int y = 0; y < MAX_Y; y++)
    {
        printf("%3d", y);

        for (int x = 0; x < MAX_X; x++)
        {
            cell_t *cell = &board->grid[x][y];

            if (cell->type == EMPTY)
            {
                printf("  .  ");
            }
            else if (cell->type == MINE)
            {
                mine_t *mine = (mine_t *)cell->data;
                const char *resource_name;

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

                printf("%-5s%s", resource_name, color_stop());
            }
            else if (cell->type == BUILDING)
            {
                building_t *building = (building_t *)cell->data;
                printf("%-5s%s", building->name, color_stop());
            }
        }
        printf("\n");
    }
}
*/
void collect_resources(board_t *board, struct position_t *position, player_t *player)
{
    struct position_t *neighbors[MAX_NEIGHBORS];
    list_neighbors(position, neighbors);
    for (int i = 0; i < MAX_NEIGHBORS; i++)
    {
        struct position_t *neighbor = neighbors[i];
        cell_t *neighbor_cell = &board->grid[PX(neighbor)][PY(neighbor)];
        if (is_valid_position(neighbor) && neighbor != NULL && neighbor_cell->type == MINE)
        {
            int *mine_resources = ((mine_t *)neighbor_cell->data)->resources;
            for (int j = 0; j < NUM_RESOURCES; j++)
            {
                player->resources[j] += mine_resources[j];
                printf("%s a récupéré des ressources à la mine (%d, %d).\n", player->name, PX(position), PY(position));
            }
        }
        else
        {
            printf("Aucune mine autour de la position (%d, %d).\n", PX(position), PY(position));
        }
    }
}

void activate_buildings(player_t *activating_player, board_t *board)
{
    worker_t *worker = &activating_player->workers[activating_player->num_free_workers];

    struct position_t *neighbors[MAX_NEIGHBORS];
    list_neighbors(worker->position, neighbors);
    int list_indices_neighbor_buildings[MAX_NEIGHBORS];
    int i = 0;
    int num_neighbor_buildings = 0;

    while (neighbors[i] != NULL && i < MAX_NEIGHBORS)
    {
        struct position_t *neighbor = neighbors[i];
        cell_t *neighbor_cell = &board->grid[PX(neighbor)][PY(neighbor)];
        if (neighbor_cell != NULL && neighbor_cell->type == BUILDING && can_afford(activating_player, (building_t *)neighbor_cell->data, "activate"))
        {
            list_indices_neighbor_buildings[num_neighbor_buildings] = i;
            num_neighbor_buildings++;
        }
        i++;
    }

    if (num_neighbor_buildings == 0)
    {
        printf("Aucun bâtiment disponible à activer à proximité.\n");
        return;
    }

    if (player_wishes())
    {
        int building_index = rand() % num_neighbor_buildings;
        struct position_t *neighbor_building = neighbors[list_indices_neighbor_buildings[building_index]];
        cell_t *building_cell = &board->grid[PX(neighbor_building)][PY(neighbor_building)];
        building_t *building = (building_t *)building_cell->data;
        player_t *owner = &array_players[building->owner_index];
        resource_add(activating_player->resources, building->supplies, activating_player->resources);
        resource_sub(activating_player->resources, building->costs, activating_player->resources);
        resource_add(owner->resources, building->costs, owner->resources);
        printf("%s activated the %s in position (%d, %d)\n", activating_player->name, building->name, PX(building->position), PY(building->position));
    }
}

void build_building(unsigned int num_players, player_t *player, board_t *board)
{
    worker_t *worker = &array_players->workers[player->num_free_workers];

    int count_affordable = 0;
    building_t *array_affordable_buildings[MAX_BUILDINGS_PER_PLAYER];
    affordable_buildings(array_affordable_buildings, player, "build");
    while (array_affordable_buildings[count_affordable] != NULL)
    {
        count_affordable++;
    }
    int decision = rand() % count_affordable;
    building_t *building = array_affordable_buildings[decision];
    resource_sub(player->resources, building->costs, player->resources);
    place_building(board, worker->position, building);
    player->buildings[player->num_buildings++] = building;
    for (unsigned int i = 0; i < num_players; i++) {
        if (&array_players[i] == player) {
            building->owner_index = i;
        }
    }
    printf("%s builded a %s in position (%d, %d)\n", player->name, building->name, PX(worker->position), PY(worker->position));
}

void affordable_buildings(building_t *array_affordable_buildings[4], player_t *player, char *action)
{
    int count = 0;
    for (int i = 0; i < 4; i++)
    {
        array_affordable_buildings[i] = NULL;
        if (can_afford(player, &buildings[i], action))
        {
            array_affordable_buildings[count] = &buildings[i];
            count++;
        }
    }
    if (count < 4)
    {
        array_affordable_buildings[count] = NULL;
    }
}

int exists_empty_position(board_t *board)
{
    for (int x = 0; x < MAX_X; x++)
    {
        for (int y = 0; y < MAX_Y; y++)
        {
            if (board->grid[x][y].type == EMPTY)
            {
                return 1;
            }
        }
    }
    return 0;
}

int player_wishes()
{
    return rand() % 2;
}

player_t *get_random_player(int num_players)
{
    int i = rand() % num_players;
    return &array_players[i];
}

player_t *next_player(int num_players, player_t *current_player)
{
    if (current_player == NULL || num_players == 0) {
        return NULL;
    }

    unsigned int player_index = -1;
    for (int i = 0; i < MAX_PLAYERS; i++)
    {
        if (&array_players[i] == current_player)
        {
            player_index = (i == num_players - 1) ? 0 : i + 1;
            break;
        }
    }
    int attempts = 0;
    while (array_players[player_index % num_players].is_eliminated == 1 && attempts < num_players )
    {
        player_index++;
        attempts++;
    }

    if (attempts == num_players) {
        return NULL;
    }

    return &array_players[player_index % num_players];
}

void reset_board(board_t *board, unsigned int num_players, unsigned int num_workers)
{
    for (unsigned int player_index = 0; player_index < num_players; player_index++)
    {
        player_t *current_player = &array_players[player_index];
        unsigned int total_to_pay[NUM_RESOURCES] = {0};

        for (unsigned int i = current_player->num_free_workers; i < num_workers; i++)
        {
            worker_t *worker = &current_player->workers[i];
            resource_add(total_to_pay, worker->maintenance_cost, total_to_pay);
            struct position_t *worker_position = current_player->workers[i].position;
            cell_t *worker_cell = &board->grid[PX(worker_position)][PY(worker_position)];
            worker_cell->type = EMPTY;
            worker_cell->data = NULL;
        }

        if (resource_le_than(total_to_pay, current_player->resources))
        {
            current_player->is_eliminated = 1;
            current_player->num_buildings = 0;
            for (unsigned int k = 0; k < current_player->num_buildings; k++)
            {
                struct position_t *building_position = current_player->buildings[k]->position;
                cell_t *building_cell = &board->grid[PX(building_position)][PY(building_position)];
                building_cell->type = EMPTY;
                building_cell->data = NULL;
            }
            printf("%s is eliminated!!\n", color_to_string(current_player->color));
        }
        else
        {
            resource_sub(current_player->resources, total_to_pay, current_player->resources);
            printf("%s payed all of his employees\n", color_to_string(current_player->color));
        }
    }
}

int remaining_players(unsigned num_players)
{
    int count = 0;
    for (unsigned int i = 0; i < num_players; i++)
    {
        player_t *player = &array_players[i];
        if (player->is_eliminated == 0)
        {
            count++;
        }
    }
    return count;
}


void is_winner(unsigned int num_players) {
    unsigned int max_gold = 0;
    unsigned int num_winners = 0;
    player_t *winner = NULL; 
    player_t *winners[MAX_PLAYERS]; 

    for (unsigned int i = 0; i < num_players; i++) {
        player_t *player = &array_players[i]; 
        if (player->resources[GOLD] > max_gold) {
            max_gold = player->resources[GOLD];
            winner = player; 
        }
    }

    for (unsigned int i = 0; i < num_players; i++) {
        player_t *player = &array_players[i];
        if (player->resources[GOLD] == max_gold) {
            winners[num_winners++] = player; 
        }
    }

    if (num_winners == 1) {
        printf("%s is the WINNER by GOLD\n", color_to_string(winner->color));
    } else {
        printf("There is a tie between %d players for the maximum gold:\n", num_winners);
        for (unsigned int i = 0; i < num_winners; i++) {
            printf("%s\n", color_to_string(winners[i]->color));
        }
    }
}

void show_winner(unsigned int num_players)
{
    if (remaining_players(num_players) > 1)
    {
        is_winner(num_players);
    }
    else if (remaining_players(num_players) == 1)
    {
        player_t *player = &array_players[0];
        while (player->is_eliminated)
        {
            player = next_player(num_players, player);
        }
        printf("%s Is The Winner!\n", color_to_string(player->color));
    }
    else
        printf("GAME OVER , all players lost :(\n");
}

int remaining_positions(board_t *board) {
    int count = 0;
    for (int x = 0; x < MAX_X; x++)
    {
        for (int y = 0; y < MAX_Y; y++)
        {
            if (board->grid[x][y].type == EMPTY)
            {
                count++;
            }
        }
    }
    return count;
}

void game_loop(board_t *board, int num_players)
{
    int N = MAX_X * MAX_Y;
    int num_workers = MIN(MAX_WORKERS_PER_PLAYER, (N / 3) / num_players);
    //player_t *players[MAX_PLAYERS];
    init_board(board);
    init_mines(board);
    show_board(board);
    init_players(num_players, num_workers);
    init_workers(num_players, num_workers);
    //show_players(players, num_players);
    //show_workers(players, num_workers);
    player_t *current_player = NULL;
    for (int i = 0; i < NUM_ROUNDS; i++)
    {
        current_player = get_random_player(num_players);
        if (remaining_players(num_players) <= 1)
        {
            break;
        }
        while (current_player->is_eliminated)
        {
            current_player = next_player(num_players, current_player);
        }
        printf("Round %d - It's %s's turn!\n", i + 1, current_player->name);
        printf("Remaining players: %d\n", remaining_players(num_players));
        printf("Remaining empty positions: %d\n", remaining_positions(board));
        printf("It's %s turn\n", current_player->name);
        while (current_player->num_free_workers > 0 && exists_empty_position(board))
        {
            place_employees_optimal(board, current_player);
            building_t *array_affordable_buildings[MAX_BUILDINGS_PER_PLAYER];
            affordable_buildings(array_affordable_buildings, current_player, "build");
            if (player_wishes() && array_affordable_buildings[0] != NULL)
            {
                build_building(num_players, current_player, board);
            }
            else
            {
                collect_resources(board, current_player->workers[current_player->num_free_workers].position, current_player);
                activate_buildings(current_player, board);
            }
            current_player = next_player(num_players, current_player);
            reset_board(board, num_players, num_workers);
            //show_players(players);
            show_board(board);
        }
    }
    show_winner(num_players);
}