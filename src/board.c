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

static mine_t mines[MAX_POSITIONS/4];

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

void place_mine(board_t *board, struct position_t *position, mine_t *mine)
{
    board->grid[PX(position)][PY(position)].type = MINE;
    board->grid[PX(position)][PY(position)].data = mine;
}

void init_mines(board_t *board)
{
    int num_mines = MAX_POSITIONS / 4;
    int mines_placed = 0;

    enum resource_t mine_types[4] = {CORN, FISH, WOOD, STONE};
    int mine_type_index = 0;

    while (mines_placed < num_mines)
    {
        int i = rand() % MAX_X;
        int j = rand() % MAX_Y;
        struct position_t *position = POS(i, j);
        if (board->grid[i][j].type == EMPTY)
        {
            mines[mines_placed].type = mine_types[mine_type_index];
            printf("Mine type : %s\n", resource_to_string(mines[mines_placed].type));

            mines[mines_placed].resources[mine_types[mine_type_index]] = 1;
            printf("mine resource %d pour le type %s\n", mines[mines_placed].resources[mine_types[mine_type_index]], resource_to_string(mines[mines_placed].type));

            mines[mines_placed].position = position;
            printf("mine position (%d, %d), %d\n", PX(mines[mines_placed].position), PY(mines[mines_placed].position), mines[mines_placed].position == POS(i, j));

            place_mine(board, position, &mines[mines_placed]);
            mines_placed++;
            mine_type_index = (mine_type_index + 1) % 4;

            if (mines_placed == num_mines)
            {
                return;
            }
        }
    }
}
/*
static building_t buildings[4] = {
    {"Farm", {0, 0, 0, 1, 0, 0}, {0, 0, 0, 0, 0, 3}, {0, 0, 0, 0, 0, 1}, {0, 1, 0, 0, 0, 0}, NULL, -1},
    {"Sawmill", {0, 0, 0, 2, 0, 0}, {0, 0, 0, 0, 0, 4}, {0, 0, 0, 0, 0, 1}, {0, 0, 0, 3, 0, 0}, NULL, -1},
    {"Pontoon", {0, 0, 0, 3, 0, 0}, {0, 0, 0, 0, 0, 5}, {0, 0, 0, 0, 0, 1}, {0, 0, 2, 0, 0, 0}, NULL, -1},
    {"Quarry", {0, 0, 0, 3, 0, 0}, {0, 0, 0, 0, 0, 5}, {0, 0, 0, 0, 0, 2}, {0, 0, 0, 0, 2, 0}, NULL, -1}
};

static player_t array_players[MAX_PLAYERS];

static building_t all_buildings[MAX_BUILDINGS_PER_PLAYER * MAX_PLAYERS];
static int building_index = 0;

void copy_array(unsigned int destination[NUM_RESOURCES], unsigned int source[NUM_RESOURCES]) {
    for (int i = 0; i < NUM_RESOURCES; i++)
    {
        destination[i] = source[i];
    }
}

building_t *init_building(unsigned int index, struct position_t *position, unsigned int player_ind) {
    printf("Index : %d, position (%d, %d) player_ind = %d, building_index = %d\n", index, PX(position), PY(position), player_ind, building_index);
    strcpy(all_buildings[building_index].name, buildings[index].name);
    copy_array(all_buildings[building_index].value, buildings[index].value);
    copy_array(all_buildings[building_index].earns, buildings[index].earns);
    copy_array(all_buildings[building_index].costs, buildings[index].costs);
    copy_array(all_buildings[building_index].supplies, buildings[index].supplies);
    all_buildings[building_index].position = position;
    all_buildings[building_index].owner_index = player_ind;
    return &all_buildings[building_index++];
}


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
    printf("Ressources du joueur %s%s%s : ", color_start(player->color), player->name, color_stop());
    for (int i = 0; i < NUM_RESOURCES; i++)
    {
        printf("%u ", player->resources[i]);
    }
    printf("\n");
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
        for (int j = 0; j < NUM_RESOURCES; j++) {
        array_players[i].resources[j] = 0;
        }

        for (int j = 0; j < MAX_BUILDINGS_PER_PLAYER; j++) {
            array_players[i].buildings[j] = NULL;
        }

    array_players[i].num_free_workers = num_workers;
    array_players[i].num_buildings = 0;
    array_players[i].is_eliminated = 0;
    array_players[i].player_index = i;
    }
}

void init_workers(unsigned int num_players, unsigned int num_workers)
{
    for (unsigned int i = 0; i < num_players; i++) {
        player_t *player = &array_players[i];
        for (unsigned int j = 0; j < num_workers; j++) {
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

void place_worker(board_t *board, struct position_t *position, worker_t *worker)
{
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
    for (int i = 0; i < 8; i++)
    {
        if (neighbors[i] == NULL) break;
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
            if (total >= best_total)
            {
                best_total = total;
                best_position = position;
            }
        }
    }
    printf("Best total resources = %d at the position (%d, %d)\n", best_total, PX(best_position), PY(best_position));
    if (best_position != NULL)
    {
        player->workers[player->num_free_workers].position = best_position;
        //printf("type position, %d\n", board->grid[PX(best_position)][PY(best_position)].type);
        place_worker(board, best_position, &player->workers[player->num_free_workers--]);
        //printf("type position, %d\n", board->grid[PX(best_position)][PY(best_position)].type);
        //printf("Worker has been placed successfully at position (%d, %d)!\n", PX(player->workers[player->num_free_workers+1].position), PY(player->workers[player->num_free_workers+1].position));
        printf("Worker has been placed successfully at position (%d, %d)!\n", PX(best_position), PY(best_position));
    }
    else
    {
        printf("No position found for the worker.\n");
    }
}

void place_building(board_t *board, struct position_t *position, building_t *building)
{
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
*/
/*
void show_board(board_t *board)
{
    for (int y = MAX_Y - 1; y >= 0; y--) {
        printf("\n\n");
        printf("  %3d  ", y); // Affichage de l'index de la ligne avec plus d'espaces

        for (int x = 0; x < MAX_X; x++) {
            cell_t *cell = &board->grid[x][y];

            if (cell->type == MINE) {
                mine_t *mine = (mine_t *)cell->data;
                const char *resource_name;
                enum color_t col;

                switch (mine->type) {
                    case CORN:
                        resource_name = "CORN";
                        col = YELLOW;
                        break;
                    case FISH:
                        resource_name = "FISH";
                        col = BLUE;
                        break;
                    case WOOD:
                        resource_name = "WOOD";
                        col = GREEN;
                        break;
                    case STONE:
                        resource_name = "STONE";
                        col = WHITE;
                        break;
                    default:
                        resource_name = "NONE";
                        col = WHITE;
                        break;
                }

                // Espaces élargis entre les colonnes
                printf("  %s%-6s%s  ", color_start(col), resource_name, color_stop());
            } 
            else if (cell->type == EMPTY) {
                // Espaces alignés pour les cellules vides
                printf("  %s%-6s%s      ", color_start(WHITE), ".", color_stop());
            } 
            else if (cell->type == BUILDING) {
                building_t *building = (building_t *)cell->data;
                // Espaces alignés pour les bâtiments
                printf("  %s%-6s%s      ", color_start(WHITE), building->name, color_stop());
            }
        }
        printf("\n");
    }
    printf("\n\n");
    printf("      "); // Décalage initial pour aligner les index des colonnes
    for (int x = 0; x < MAX_X; x++) {
        printf("%-16d", x); // Espaces alignés sous les colonnes
    }
    printf("\n\n");
}
*/
/*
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
                enum color_t col; 

                switch (mine->type) {
                    case CORN:
                        resource_name = "CORN";
                        col = YELLOW;
                        break;
                    case FISH:
                        resource_name = "FISH";
                        col = BLUE;
                        break;
                    case WOOD:
                        resource_name = "WOOD";
                        col = GREEN;
                        break;
                    case STONE:
                        resource_name = "STONE";
                        col = WHITE;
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

void collect_resources(board_t *board, struct position_t *position, player_t *player)
{   
    int valid_neighbors = 0;
    struct position_t *neighbors[MAX_NEIGHBORS];
    list_neighbors(position, neighbors);
    for (int i = 0; i < MAX_NEIGHBORS; i++)
    {
        struct position_t *neighbor = neighbors[i];
        cell_t *neighbor_cell = &board->grid[PX(neighbor)][PY(neighbor)];
        if (is_valid_position(neighbor) && neighbor_cell->type == MINE)
        {
            mine_t *mine = (mine_t *)neighbor_cell->data;
            unsigned int mine_resources[NUM_RESOURCES] = {0};
            copy_array(mine_resources, ((mine_t *)neighbor_cell->data)->resources);
            player->resources[mine->type] += mine_resources[mine->type];
            printf("%s%s%s a récupéré des ressources à la mine (%d, %d).\n", color_start(player->color), player->name, color_stop(), PX(neighbor_cell->position), PY(neighbor_cell->position));
            valid_neighbors++;
        }
    }
    if (valid_neighbors == 0) {
        printf("Aucune mine autour de la position (%d, %d).\n", PX(position), PY(position));
    }
}

void activate_buildings(player_t *activating_player, board_t *board, struct position_t *position)
{
    //printf("worker position (%d, %d).\n", PX(activating_player->workers[activating_player->num_free_workers+1].position), PY(activating_player->workers[activating_player->num_free_workers+1].position));
    struct position_t *neighbors[MAX_NEIGHBORS];
    list_neighbors(position, neighbors);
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
        int building_i = rand() % num_neighbor_buildings;
        struct position_t *neighbor_building = neighbors[list_indices_neighbor_buildings[building_i]];
        cell_t *building_cell = &board->grid[PX(neighbor_building)][PY(neighbor_building)];
        building_t *building = (building_t *)building_cell->data;
        player_t *owner = &array_players[building->owner_index];
        resource_add(activating_player->resources, building->supplies, activating_player->resources);
        resource_sub(activating_player->resources, building->costs, activating_player->resources);
        resource_add(owner->resources, building->costs, owner->resources);
        printf("%s%s%s activated the %s in position (%d, %d)\n", color_start(activating_player->color), activating_player->name, color_stop(), building->name, PX(building->position), PY(building->position));
    }
}

void build_building(unsigned int num_players, player_t *player, board_t *board, struct position_t *position)
{
    int player_i = -1;
    //printf("worker position (%d, %d).\n", PX(activating_player->workers[activating_player->num_free_workers+1].position), PY(activating_player->workers[activating_player->num_free_workers].position));
    //worker_t *worker = &array_players->workers[player->num_free_workers+1];
    for (unsigned int i = 0; i < num_players; i++) {
        if (&array_players[i] == player) {
            player_i = i;
        }
    }
    int array_index_affordable_buildings[4];
    int decision = rand() % affordable_buildings(array_index_affordable_buildings, player, "build");
    int building_ind = array_index_affordable_buildings[decision];
    building_t *building = init_building(building_ind, position, player_i);
    resource_sub(player->resources, building->costs, player->resources);
    //printf("type position, %d\n", board->grid[PX(position)][PY(position)].type);
    place_building(board, position, building);
    //printf("type position, %d\n", board->grid[PX(position)][PY(position)].type);
    player->buildings[player->num_buildings++] = building;
    printf("%s%s%s builded a %s in position (%d, %d)\n", color_start(player->color), player->name, color_stop(), building->name, PX(position), PY(position));
}

int affordable_buildings(int array_index_affordable_buildings[4], player_t *player, char *action)
{
    int count = 0;
    for (int i = 0; i < 4; i++) {
        array_index_affordable_buildings[i] = 0;
    }
    for (int i = 0; i < 4; i++)
    {
        if (can_afford(player, &buildings[i], action))
        {
            array_index_affordable_buildings[count] = i;
            count++;
        }
    }
    if (count < 4)
    {
        array_index_affordable_buildings[count] = -1 ;
    }
    return count;
}
*/
/*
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
*/
/*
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
    unsigned int next_player_index = -1;
    for (int i = 0; i < MAX_PLAYERS; i++)
    {
        if (&array_players[i] == current_player)
        {
            next_player_index = (i == num_players - 1) ? 0 : i + 1;
            break;
        }
    }*/
    /*int attempts = 0;
    while (array_players[next_player_index].is_eliminated == 1 && attempts < num_players)
    {
        next_player_index++;
        //attempts++;
    }
    if (attempts == num_players) {
        printf("attempts : %d\n", attempts);
        printf("num_players : %d\n", num_players);
        printf("salut condition b\n");
        return NULL;
    }
    *//*
    return &array_players[next_player_index];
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
        current_player->num_free_workers = num_workers;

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
*/
/*
void game_loop(board_t *board, int num_players)
{
    int N = MAX_X * MAX_Y;
    int num_workers = MIN(MAX_WORKERS_PER_PLAYER, (N / 3) / num_players);
    init_board(board);
    for (int i = 0;i<MAX_X;i++){
        for (int j = 0; j<MAX_Y;j++){
            printf("cell (%d, %d) type = %d data_initialized : %d  has position %d (%d, %d) (%d, %d))\n",i,j,board->grid[i][j].type,
            board->grid[i][j].data==NULL,board->grid[i][j].position == POS(i,j), PX(board->grid[i][j].position), PY(board->grid[i][j].position),
            PX(POS(i,j)),PY(POS(i,j)));
        }
    }
    for (int i = 0; i < N/4; i++) {
        printf(" before mine type %d position (%d, %d) \n", mines[i].type, PX(mines[i].position), PY(mines[i].position));
    }
    init_mines(board);
    for (int i = 0; i < N/4; i++) {
        printf(" after mine type %d et à l'indice %d il y a %d position (%d, %d) \n", mines[i].type,mines[i].type,mines[i].resources[mines[i].type], PX(mines[i].position), PY(mines[i].position));
    }
    show_board(board);*/
    /*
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
        printf("-----Round %d!-----\n", i + 1);
        printf("Remaining players: %d\n", remaining_players(num_players));
        int i = 0;
        while (current_player->num_free_workers > 0 && remaining_positions(board) > 0)
        {
            printf("Remaining empty positions: %d\n", remaining_positions(board));
            printf("It's %s%s%s turn\n", color_start(current_player->color), current_player->name, color_stop());
            place_employees_optimal(board, current_player);
            //printf("Worker has been placed successfully at position (%d, %d)!\n", PX(current_player->workers[current_player->num_free_workers+1].position), PY(current_player->workers[current_player->num_free_workers+1].position));
            int array_index_affordable_buildings[MAX_BUILDINGS_PER_PLAYER];
            affordable_buildings(array_index_affordable_buildings, current_player, "build");
            struct position_t *position = current_player->workers[current_player->num_free_workers+1].position;
            if (!player_wishes() && array_index_affordable_buildings[0] != -1)
            {
                build_building(num_players, current_player, board, position);
                printf("building name : %s at position (%d, %d)\n", all_buildings[building_index-1].name, PX(all_buildings[building_index-1].position), PY(all_buildings[building_index-1].position));
                printf("l'indice i = %d\n", i);
                i++;
            }
            else
            {
                collect_resources(board, position, current_player);
                activate_buildings(current_player, board, position);
            }
            current_player = next_player(num_players, current_player);
            reset_board(board, num_players, num_workers);
            //show_players(players);
            show_board(board);
        }
    }
    show_winner(num_players);
    *//*
}*/