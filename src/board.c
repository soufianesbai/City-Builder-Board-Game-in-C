#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "color.h"
#include "position.h"
#include "resource.h"
#include "board.h"

#define NUM_ROUNDS 4
#define MIN(a, b) (((a) < (b)) ? (a) : (b))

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

void init_mines(board_t *board, mine_t mines[MAX_POSITIONS/4])
{
    for (int i = 0; i < MAX_POSITIONS / 4; i++) {
        for (int j = 0; j < NUM_RESOURCES; j++) {
            mines[i].resources[j] = 0;
        } 
    }
    int num_mines = MAX_POSITIONS / 4;
    int mines_placed = 0;

    enum resource_t mine_types[4] = {CORN, FISH, WOOD, STONE};
    int mine_type_index = 0;

    while (mines_placed < num_mines)
    {
        int i = rand() % MAX_X;
        int j = rand() % MAX_Y;
        
        if (board->grid[i][j].type == EMPTY)
        {
            struct position_t *position = POS(i, j);
            mine_t *mine = &mines[mines_placed];
            mine->type = mine_types[mine_type_index];
            mine->resources[mine_types[mine_type_index]] = 1;
            mine->position = position;
            place_mine(board, position, mine);
            mines_placed++;
            mine_type_index = (mine_type_index + 1) % 4;
        }
        if (mines_placed == num_mines)
        {
                return;
        }
    }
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
            else if (cell->type == WORKER) {
                //worker_t *worker = (worker_t *)cell->data;
                printf("\t%s%-5s%s", color_start(WHITE), "worker", color_stop());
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

void place_worker(board_t *board, struct position_t *position, worker_t *worker)
{
    board->grid[PX(position)][PY(position)].type = WORKER;
    board->grid[PX(position)][PY(position)].data = worker;
    worker->position = position;
}

unsigned int total_resources(struct position_t *position, board_t *board)
{
    if (!is_valid_position(position))
    {
        return 0;
    }

    struct position_t *neighbors[MAX_NEIGHBORS] = {NULL}; 
    list_neighbors(position, neighbors);

    unsigned int total = 0;
    for (int i = 0; i < MAX_NEIGHBORS; i++) 
    {
        if (neighbors[i] == NULL)
        {
            break;
        }

        struct position_t *neighbor = neighbors[i];

        if (PX(neighbor) >= MAX_X || PY(neighbor) >= MAX_Y)
        {
            continue; 
        }

        cell_t *cell = &board->grid[PX(neighbor)][PY(neighbor)];
        if (cell != NULL && cell->type == MINE && cell->data != NULL)
        {
            mine_t *mine = (mine_t *)cell->data;

            total += mine->resources[WOOD] + mine->resources[FISH] +
                     mine->resources[STONE] + mine->resources[CORN];
        }
    }
    return total;
}
/*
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
*/  
void place_employees_optimal(board_t *board, player_t *player)
{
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
    //printf("Best total resources = %d at the position (%d, %d)\n", best_total, PX(best_position), PY(best_position));
    if (best_position != NULL)
    {
        player->workers[player->num_free_workers].position = best_position;
        //printf("type position, %d\n", board->grid[PX(best_position)][PY(best_position)].type);
        place_worker(board, best_position, &player->workers[player->num_free_workers--]);
        //printf("type position, %d\n", board->grid[PX(best_position)][PY(best_position)].type);
        //printf("Worker has been placed successfully at position (%d, %d)!\n", PX(player->workers[player->num_free_workers+1].position), PY(player->workers[player->num_free_workers+1].position));
        //printf("Worker has been placed successfully at position (%d, %d)!\n", PX(best_position), PY(best_position));
        //printf("Placing worker at position (%d, %d)\n", PX(best_position), PY(best_position));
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
    building->position = position;
}

void collect_resources(board_t *board, struct position_t *position, player_t *player, int print)
{   
    int valid_neighbors = 0;
    struct position_t *neighbors[MAX_NEIGHBORS] = {NULL};
    list_neighbors(position, neighbors);
    for (int i = 0; i < MAX_NEIGHBORS; i++)
    {
        struct position_t *neighbor = neighbors[i];
        if (neighbor == NULL) continue; 
        if (!is_valid_position(neighbor)) continue;
        cell_t *neighbor_cell = &board->grid[PX(neighbor)][PY(neighbor)];
        if (is_valid_position(neighbor) && neighbor_cell->type == MINE)
        {
            mine_t *mine = (mine_t *)neighbor_cell->data;
            unsigned int mine_resources[NUM_RESOURCES] = {0};
            copy_array(mine_resources, ((mine_t *)neighbor_cell->data)->resources);
            player->resources[mine->type] += mine_resources[mine->type];
            if (print == 1) {
            printf("%s%s%s a récupéré des ressources à la mine (%d, %d).\n", color_start(player->color), color_to_string(player->color), color_stop(), PX(neighbor_cell->position), PY(neighbor_cell->position));
            }
            valid_neighbors++;
        }
    }
    if (print == 1) {
        if (valid_neighbors == 0) {
            printf("Aucune mine autour de la position (%d, %d).\n", PX(position), PY(position));
        }
    }
}

void activate_buildings(player_t array_players[MAX_PLAYERS], player_t *activating_player, board_t *board, struct position_t *position, int print)
{
    //printf("worker position (%d, %d).\n", PX(activating_player->workers[activating_player->num_free_workers+1].position), PY(activating_player->workers[activating_player->num_free_workers+1].position));
    struct position_t *neighbors[MAX_NEIGHBORS] = {NULL};
    list_neighbors(position, neighbors);
    int list_indices_neighbor_buildings[MAX_NEIGHBORS];
    int i = 0;
    int num_neighbor_buildings = 0;

    while (i < MAX_NEIGHBORS && is_valid_position(neighbors[i]))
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
        if (print == 1) {
            printf("Aucun bâtiment disponible à activer à proximité.\n");
        }
        return;
    }

    int building_i = rand() % num_neighbor_buildings;
    struct position_t *neighbor_building = neighbors[list_indices_neighbor_buildings[building_i]];
    cell_t *building_cell = &board->grid[PX(neighbor_building)][PY(neighbor_building)];
    building_t *building = (building_t *)building_cell->data;
    player_t *owner = &array_players[building->player_index];
    resource_add(activating_player->resources, building->supplies, activating_player->resources);
    resource_sub(activating_player->resources, building->costs, activating_player->resources);
    resource_add(owner->resources, building->costs, owner->resources);
    if (print == 1) {
        printf("%s%s%s activated the %s in position (%d, %d)\n", color_start(activating_player->color), color_to_string(activating_player->color), color_stop(), building->name, PX(building->position), PY(building->position));
    }
}

void build_building(building_t array_buildings[MAX_BUILDINGS_PER_PLAYER * MAX_PLAYERS], player_t array_players[MAX_PLAYERS], unsigned int num_players, player_t *player, board_t *board, struct position_t *position, unsigned int *building_index, int print)
{
    int player_i = -1;
    //printf("worker position (%d, %d).\n", PX(activating_player->workers[activating_player->num_free_workers+1].position), PY(activating_player->workers[activating_player->num_free_workers].position));
    //worker_t *worker = &array_players->workers[player->num_free_workers+1];
    for (unsigned int i = 0; i < num_players; i++) {
        if (&array_players[i] == player) {
            player_i = i;
            break;
        }
    }
    int array_index_affordable_buildings[4];
    int decision = rand() % affordable_buildings(array_index_affordable_buildings, player, "build");
    int building_ind = array_index_affordable_buildings[decision];
    building_t *building = init_building(array_buildings, position, player_i, building_ind, building_index);
    resource_sub(player->resources, building->value, player->resources);
    resource_add(player->resources, building->earns, player->resources);
    //printf("type position, %d\n", board->grid[PX(position)][PY(position)].type);
    place_building(board, position, building);
    //printf("type position, %d\n", board->grid[PX(position)][PY(position)].type);
    player->buildings[player->num_buildings++] = building;
    if (print == 1) {
    printf("%s%s%s builded a %s in position (%d, %d)\n", color_start(player->color), color_to_string(player->color), color_stop(), building->name, PX(position), PY(position));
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

void reset_board(board_t *board, unsigned int num_players, unsigned int num_workers, player_t players[MAX_PLAYERS], int print)
{
    for (unsigned int player_index = 0; player_index < num_players; player_index++)
    {
        player_t *current_player = &players[player_index];
        unsigned int total_to_pay[NUM_RESOURCES] = {0};

        for (unsigned int i = current_player->num_free_workers; i < num_workers; i++)
        {
            worker_t *worker = &current_player->workers[i];
            resource_add(total_to_pay, worker->maintenance_cost, total_to_pay);
            struct position_t *worker_position = worker->position;
            if (worker_position != NULL) {
                cell_t *worker_cell = &board->grid[PX(worker_position)][PY(worker_position)];
                worker_cell->type = EMPTY;
                worker_cell->data = NULL;
            }
        }
        current_player->num_free_workers = num_workers;
        if (resource_le_than(current_player->resources, total_to_pay))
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
            if (print == 1) {
                printf("%s is eliminated!!\n", color_to_string(current_player->color));
            }
        }
        else
        {
            resource_sub(current_player->resources, total_to_pay, current_player->resources);
            if (print == 1) {
                printf("%s payed all of his employees\n", color_to_string(current_player->color));
            }
        }
    }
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
/*
//--------------------------------------------------------- Achievement 2 ---------------------------------------------------------//
void explore_cluster(board_t *board, mine_t mines[MAX_POSITIONS / 4], int visited[MAX_POSITIONS / 4], int *size, int index) {
    visited[index] = 1;  
    (*size)++;  

    struct position_t *neighbors[MAX_NEIGHBORS] = {NULL};
    list_neighbors(mines[index].position, neighbors);  

    
    for (int i = 0; i < MAX_NEIGHBORS; i++) {
        if (neighbors[i] == NULL) break;  

        for (int j = 0; j < MAX_POSITIONS / 4; j++) {
            if (PX(mines[j].position) == PX(neighbors[i]) && PY(mines[j].position) == PY(neighbors[i])) {
                if (visited[j] == 0) {
                    explore_cluster(board, mines, visited, size, j);  
                }
            }
        }
    }
}

void clusters_size(int cluster_size[MAX_POSITIONS / 4], board_t *board, mine_t mines[MAX_POSITIONS / 4]) {
    int visited[MAX_POSITIONS / 4] = {0};  

    for (int i = 0; i < MAX_POSITIONS / 4; i++) {
        if (visited[i] == 0) {  
            int size = 0;  
            explore_cluster(board, mines, visited, &size, i);  
            cluster_size[i] = size;  
        }
    }
}

int cout_clusters(int cluster_size[MAX_POSITIONS / 4]) {
    int cout = 0;
    for (int i = 0; i < MAX_POSITIONS / 4; i++) {
        cout += cluster_size[i] * cluster_size[i];  
    }
    return cout;
}

void init_mines(board_t *board, mine_t mines[MAX_POSITIONS/4])
{
    for (int i = 0; i < MAX_POSITIONS / 4; i++) {
        for (int j = 0; j < NUM_RESOURCES; j++) {
            mines[i].resources[j] = 0;
        } 
    }
    int num_mines = MAX_POSITIONS / 4;
    int mines_placed = 0;

    enum resource_t mine_types[4] = {CORN, FISH, WOOD, STONE};
    int mine_type_index = 0;

    while (mines_placed < num_mines)
    {
        int i = rand() % MAX_X;
        int j = rand() % MAX_Y;
        
        if (board->grid[i][j].type == EMPTY)
        {
            struct position_t *position = POS(i, j);
            mine_t *mine = &mines[mines_placed];
            mine->type = mine_types[mine_type_index];
            mine->resources[mine_types[mine_type_index]] = 1;
            mine->position = position;
            place_mine(board, position, mine);
            mines_placed++;
            mine_type_index = (mine_type_index + 1) % 4;
        }
        if (mines_placed == num_mines)
        {
                return;
        }
    }
}

void optimize_mine_placement(int cluster_size[MAX_POSITIONS / 4], board_t *board, mine_t mines[MAX_POSITIONS / 4]) {
    init_mines(board, mines);      
    
    clusters_size(cluster_size, board, mines);
    int initial_cost = cout_clusters(cluster_size);  

    int best_cost = initial_cost;  
    mine_t best_mines[MAX_POSITIONS / 4];  

    memcpy(best_mines, mines, sizeof(mine_t) * (MAX_POSITIONS / 4));

    for (int i = 0; i < 100; i++) {
        init_mines(board, mines);      
        
        clusters_size(cluster_size, board, mines);  
        int new_cost = cout_clusters(cluster_size);  

        if (new_cost < best_cost) {
            best_cost = new_cost;
            memcpy(best_mines, mines, sizeof(mine_t) * (MAX_POSITIONS / 4));
            printf("New best cost : %d\n", best_cost);
        }
    }

    memcpy(mines, best_mines, sizeof(mine_t) * (MAX_POSITIONS / 4));
    printf("Best cost after optimization: %d\n", best_cost);
}

void optimize_mine_placement(int cluster_size[MAX_POSITIONS / 4], board_t *board, mine_t mines[MAX_POSITIONS / 4]) {

    int best_cost = 0;  
    mine_t best_mines[MAX_POSITIONS / 4];

    memcpy(best_mines, mines, sizeof(mine_t) * (MAX_POSITIONS / 4));
    for (int i = 0; i < 1; i++) {  
        init_mines(board, mines);      
        clusters_size(cluster_size, board, mines);
        int new_cost = cout_clusters(cluster_size);
        if (new_cost > initial_cost) {
            initial_cost = new_cost;
            printf("New cost : %d\n", new_cost);
        }
    }
}*/
//---------------------------------------------------------------------------------------------------------------------------------//

void game_loop(board_t *board, int num_players)
{
    int N = MAX_X * MAX_Y;
    int num_workers = MIN(MAX_WORKERS_PER_PLAYER, (N / 3) / num_players);
    init_board(board);
    /*
    for (int i = 0; i < MAX_X; i++) {
        for (int j = 0; j < MAX_Y; j++) {
            printf("type : %d\n", board->grid[i][j].type == EMPTY);
            printf("data : %d\n", board->grid[i][j].data == NULL);
        }
    }
    */
    mine_t mines[MAX_POSITIONS/4];
    //int cluster_size[MAX_POSITIONS / 4] = {0};
    init_mines(board, mines);
    /*
    int count = 0;
    for (int i = 0; i < MAX_X; i++) {
        for (int j = 0; j < MAX_Y; j++) {
            if (board->grid[i][j].type == MINE) count++;
        }
    }
    printf("nombre de mines à placer : %d et nombre de mines placés est : %d\n", MAX_POSITIONS/4, count); 
    */
    show_board(board);    
    player_t array_players[MAX_PLAYERS];
    init_players(num_players, num_workers, array_players);
    /*
    for (int i = 0; i < num_players; i++) {
        printf("000Player : %s, resources : %d, %d, %d, %d, %d, %d, num_free_workers : %d (num_workers =%d), num buildings : %d, is eliminated : %d\n", color_to_string(array_players[i].color), array_players[i].resources[0], array_players[i].resources[1], array_players[i].resources[2], array_players[i].resources[3], array_players[i].resources[4], array_players[i].resources[5], array_players[i].num_free_workers, num_workers, array_players[i].num_buildings, array_players[i].is_eliminated);
    }
    */
    building_t all_buildings[MAX_BUILDINGS_PER_PLAYER * MAX_PLAYERS];
    unsigned int building_index = 0;
    //show_players(players, num_players);
    //show_workers(players, num_workers);
    player_t *current_player = NULL;
    for (int i = 0; i < NUM_ROUNDS; i++)
    {
        if (remaining_players(num_players, array_players) <= 1)
        {
            break;
        }
        printf("---------------Round %d!---------------\n", i + 1);
        printf("Remaining players: %d\n", remaining_players(num_players, array_players));   
        current_player = get_random_player(num_players, array_players);
        //printf("111Player : %s, resources : %d, %d, %d, %d, %d, %d, num_free_workers : %d (num_workers =%d), num buildings : %d, is eliminated : %d\n", color_to_string(current_player->color), current_player->resources[0], current_player->resources[1], current_player->resources[2], current_player->resources[3], current_player->resources[4], current_player->resources[5], current_player->num_free_workers, num_workers, current_player->num_buildings, current_player->is_eliminated);
        //printf("222Player : %s, resources : %d, %d, %d, %d, %d, %d, num_free_workers : %d (num_workers =%d), num buildings : %d, is eliminated : %d\n", color_to_string(current_player->color), current_player->resources[0], current_player->resources[1], current_player->resources[2], current_player->resources[3], current_player->resources[4], current_player->resources[5], current_player->num_free_workers, num_workers, current_player->num_buildings, current_player->is_eliminated);
        printf("Remaining empty positions: %d\n", remaining_positions(board));
        //int i = 0;
        /*
        for (int j = 0; j < num_players; j++) {
            for (int k = 0; k < NUM_RESOURCES; k++) {
                array_players[j].resources[k] = 10;
            }
        }
        */
        while (current_player->num_free_workers != 0 && remaining_positions(board) > 0)
        {
            printf("It's %s%s%s turn\n", color_start(current_player->color), color_to_string(current_player->color), color_stop());
            //printf("current player free workers: %d and remaining positions : %d\n", current_player->num_free_workers, remaining_positions(board));
            /*
            for (int j = 0; j < num_players; j++) {
                printf("Player : %s, resources : %d, %d, %d, %d, %d, %d, num_free_workers : %d (num_workers =%d), num buildings : %d, is eliminated : %d\n", color_to_string(array_players[j].color), array_players[j].resources[0], array_players[j].resources[1], array_players[j].resources[2], array_players[j].resources[3], array_players[j].resources[4], array_players[j].resources[5], array_players[j].num_free_workers, num_workers, array_players[j].num_buildings, array_players[j].is_eliminated);       
                for (int i = 0; i < num_workers; i++) {
                    printf("worker maintenance cost : %d %d %d %d %d %d\n", current_player->workers[i].maintenance_cost[0], current_player->workers[i].maintenance_cost[1], current_player->workers[i].maintenance_cost[2], current_player->workers[i].maintenance_cost[3], current_player->workers[i].maintenance_cost[4], current_player->workers[i].maintenance_cost[5]);
                }
            }
            */
            place_employees_optimal(board, current_player);
            //printf("current player free workers: %d and remaining positions : %d\n", current_player->num_free_workers, remaining_positions(board));
            printf("Worker has been placed successfully at position (%d, %d)!\n", PX(current_player->workers[current_player->num_free_workers + 1].position), PY(current_player->workers[current_player->num_free_workers + 1].position));
            //printf("call type : %d and type data : %d\n", board->grid[PX(current_player->workers[current_player->num_free_workers + 1].position)][PY(current_player->workers[current_player->num_free_workers + 1].position)].type == WORKER, board->grid[PX(current_player->workers[current_player->num_free_workers + 1].position)][PY(current_player->workers[current_player->num_free_workers + 1].position)].data == &current_player->workers[current_player->num_free_workers+1] );
            int array_index_affordable_buildings[MAX_BUILDINGS_PER_PLAYER];
            struct position_t *position = current_player->workers[current_player->num_free_workers+1].position;
            //collect_resources(board, position, current_player, 1);
            //printf("333Player : %s, resources : %d, %d, %d, %d, %d, %d, num_free_workers : %d (num_workers =%d), num buildings : %d, is eliminated : %d\n", color_to_string(current_player->color), current_player->resources[0], current_player->resources[1], current_player->resources[2], current_player->resources[3], current_player->resources[4], current_player->resources[5], current_player->num_free_workers, num_workers, current_player->num_buildings, current_player->is_eliminated);       
            /*
            for (int j = 0; j < num_players; j++) {
                printf("after placing Player : %s, resources : %d, %d, %d, %d, %d, %d, num_free_workers : %d (num_workers =%d), num buildings : %d, is eliminated : %d\n", color_to_string(array_players[j].color), array_players[j].resources[0], array_players[j].resources[1], array_players[j].resources[2], array_players[j].resources[3], array_players[j].resources[4], array_players[j].resources[5], array_players[j].num_free_workers, num_workers, array_players[j].num_buildings, array_players[j].is_eliminated);       
                for (int i = 0; i < num_workers; i++) {
                    printf("worker maintenance cost : %d %d %d %d %d %d\n", current_player->workers[i].maintenance_cost[0], current_player->workers[i].maintenance_cost[1], current_player->workers[i].maintenance_cost[2], current_player->workers[i].maintenance_cost[3], current_player->workers[i].maintenance_cost[4], current_player->workers[i].maintenance_cost[5]);
                }
            }
            */
            if (affordable_buildings(array_index_affordable_buildings, current_player, "build") > 0 && player_wishes())
            {
                /*
                for (int k = 0; k < 4; k++) {
                    printf("%d\n", array_index_affordable_buildings[k]);
                    building_t *building = get_building_adress(array_index_affordable_buildings[k]);
                    //printf("affordable : %s\n", building->name);
                }
                */
                build_building(all_buildings, array_players, num_players, current_player, board, position, &building_index, 1);
                /*
                printf("building name : %s at position (%d, %d)\n", all_buildings[building_index-1].name, PX(all_buildings[building_index-1].position), PY(all_buildings[building_index-1].position));
                building_t *buildingg = (building_t *)board->grid[PX(all_buildings[building_index-1].position)][PY(all_buildings[building_index-1].position)].data;
                printf("Dans le plateau, la case (%d, %d) est de type building %d: et contient : %s\n", PX(all_buildings[building_index-1].position), PY(all_buildings[building_index-1].position), board->grid[PX(all_buildings[building_index-1].position)][PY(all_buildings[building_index-1].position)].type == BUILDING, buildingg->name);
                printf("l'indice i = %d\n", i);
                i++;
                */
            }
            else
            {
                collect_resources(board, position, current_player, 1);
                /*
                for (int j = 0; j < num_players; j++) {
                    printf("after collecting Player : %s, resources : %d, %d, %d, %d, %d, %d, num_free_workers : %d (num_workers =%d), num buildings : %d, is eliminated : %d\n", color_to_string(array_players[j].color), array_players[j].resources[0], array_players[j].resources[1], array_players[j].resources[2], array_players[j].resources[3], array_players[j].resources[4], array_players[j].resources[5], array_players[j].num_free_workers, num_workers, array_players[j].num_buildings, array_players[j].is_eliminated);       
                    for (int i = 0; i < num_workers; i++) {
                        printf("worker maintenance cost : %d %d %d %d %d %d\n", current_player->workers[i].maintenance_cost[0], current_player->workers[i].maintenance_cost[1], current_player->workers[i].maintenance_cost[2], current_player->workers[i].maintenance_cost[3], current_player->workers[i].maintenance_cost[4], current_player->workers[i].maintenance_cost[5]);
                    }
                }
                */
                activate_buildings(array_players, current_player, board, position, 1);
                /*
                for (int j = 0; j < num_players; j++) {
                    printf("after activation Player : %s, resources : %d, %d, %d, %d, %d, %d, num_free_workers : %d (num_workers =%d), num buildings : %d, is eliminated : %d\n", color_to_string(array_players[j].color), array_players[j].resources[0], array_players[j].resources[1], array_players[j].resources[2], array_players[j].resources[3], array_players[j].resources[4], array_players[j].resources[5], array_players[j].num_free_workers, num_workers, array_players[j].num_buildings, array_players[j].is_eliminated);       
                    for (int i = 0; i < num_workers; i++) {
                        printf("worker maintenance cost : %d %d %d %d %d %d\n", current_player->workers[i].maintenance_cost[0], current_player->workers[i].maintenance_cost[1], current_player->workers[i].maintenance_cost[2], current_player->workers[i].maintenance_cost[3], current_player->workers[i].maintenance_cost[4], current_player->workers[i].maintenance_cost[5]);
                    }
                }
                */
            }
            show_board(board);
            current_player = next_player(num_players, current_player, array_players);
            //show_players(players);*/
        }
        /*
        for (int j = 0; j < num_players; j++) {
            printf("444Player : %s, resources : %d, %d, %d, %d, %d, %d, num_free_workers : %d (num_workers =%d), num buildings : %d, is eliminated : %d\n", color_to_string(array_players[j].color), array_players[j].resources[0], array_players[j].resources[1], array_players[j].resources[2], array_players[j].resources[3], array_players[j].resources[4], array_players[j].resources[5], array_players[j].num_free_workers, num_workers, array_players[j].num_buildings, array_players[j].is_eliminated);       
            for (int i = 0; i < num_workers; i++) printf("worker maintenance cost : %d %d %d %d %d %d\n", current_player->workers[i].maintenance_cost[0], current_player->workers[i].maintenance_cost[1], current_player->workers[i].maintenance_cost[2], current_player->workers[i].maintenance_cost[3], current_player->workers[i].maintenance_cost[4], current_player->workers[i].maintenance_cost[5]);
        }
        */
        reset_board(board, num_players, num_workers, array_players, 1);
        /*
        for (int j = 0; j < num_players; j++) {
            printf("555Player : %s, resources : %d, %d, %d, %d, %d, %d, num_free_workers : %d (num_workers =%d), num buildings : %d, is eliminated : %d\n", color_to_string(array_players[j].color), array_players[j].resources[0], array_players[j].resources[1], array_players[j].resources[2], array_players[j].resources[3], array_players[j].resources[4], array_players[j].resources[5], array_players[j].num_free_workers, num_workers, array_players[j].num_buildings, array_players[j].is_eliminated);       
            for (int i = 0; i < num_workers; i++) printf("worker maintenance cost : %d %d %d %d %d %d\n", current_player->workers[i].maintenance_cost[0], current_player->workers[i].maintenance_cost[1], current_player->workers[i].maintenance_cost[2], current_player->workers[i].maintenance_cost[3], current_player->workers[i].maintenance_cost[4], current_player->workers[i].maintenance_cost[5]);
        }
        */
        show_board(board);
    }
    show_winner(num_players, array_players);
}