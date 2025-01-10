#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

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

void init_board_infernal(board_t *board)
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
    for (int i = 0; i < MAX_X; i++)
    {
        for (int j = 0; j < MAX_Y; j++)
        {
            if (i % 2 != 0 && j % 2 != 0) {
                board->grid[i][j].type = INVALID;
                board->grid[i][j].data = NULL;
                board->grid[i][j].position = POS(i, j);
            }
        }
    }
}

void place_mine(board_t *board, struct position_t *position, mine_t *mine)
{
    board->grid[PX(position)][PY(position)].type = MINE;
    board->grid[PX(position)][PY(position)].data = mine;
}

int valid_mine(board_t *board, struct position_t *position) {
    struct position_t *neighbors[MAX_NEIGHBORS] = {NULL};
    list_neighbors(position, neighbors);
    for (int i = 0; i < MAX_NEIGHBORS; i++) {
        if (board->grid[PX(neighbors[i])][PY(neighbors[i])].type == EMPTY)
        {
            return 1;
        }
    }
    return 0;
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
        struct position_t *position = POS(rand() % MAX_X, rand() % MAX_Y);
        if (board->grid[PX(position)][PY(position)].type == EMPTY && valid_mine(board, position))
        {
            mine_t *mine = &mines[mines_placed];
            mine->type = mine_types[mine_type_index];
            mine->resources[mine_types[mine_type_index]] = 1;
            mine->position = position;
            place_mine(board, position, mine);
            mines_placed++;
            mine_type_index = (mine_type_index + 1) % 4;
        }
    }
    return;
}

void show_board(board_t *board, player_t players[MAX_PLAYERS])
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
                printf("\t%s%-5s%s", color_start(players[building->player_index].color), building->name, color_stop());
            }
            else if (cell->type == WORKER) {
                printf("\t%s%-5s%s", color_start(WHITE), ".", color_stop());
            }
            else if (cell->type == INVALID) {
                printf("\t%s%-5s%s", color_start(RED), "INVALID", color_stop());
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
        if (!is_valid_position(neighbors[i]))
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
    if (best_position != NULL)
    {
        player->workers[player->num_free_workers].position = best_position;
        place_worker(board, best_position, &player->workers[player->num_free_workers--]);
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
        if (neighbors[i] != NULL && is_valid_position(neighbor) && neighbor_cell->type == MINE)
        {
            mine_t *mine = (mine_t *)neighbor_cell->data;
            unsigned int mine_resources[NUM_RESOURCES] = {0};
            copy_array(mine_resources, ((mine_t *)neighbor_cell->data)->resources);
            player->resources[mine->type] += mine_resources[mine->type];
            if (print == 1) {
            printf("%s%s%s had collected ressources at the mine (%d, %d).\n", color_start(player->color), color_to_string(player->color), color_stop(), PX(neighbor_cell->position), PY(neighbor_cell->position));
            }
            valid_neighbors++;
        }
    }
    if (print == 1) {
        if (valid_neighbors == 0) {
            printf("No resources to collect at the position (%d, %d).\n", PX(position), PY(position));
        }
    }
}

void activate_buildings(player_t array_players[MAX_PLAYERS], player_t *activating_player, board_t *board, struct position_t *position, int print)
{
    struct position_t *neighbors[MAX_NEIGHBORS] = {NULL};
    list_neighbors(position, neighbors);
    int list_indices_neighbor_buildings[MAX_NEIGHBORS];
    int i = 0;
    int num_neighbor_buildings = 0;

    while (i < MAX_NEIGHBORS && neighbors[i] != NULL && is_valid_position(neighbors[i]))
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
            printf("No building available to activate.\n");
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
    for (unsigned int i = 0; i < num_players; i++) {
        if (&array_players[i] == player) {
            player_i = i;
            break;
        }
    }
    int array_index_affordable_buildings[10];
    int decision = rand() % affordable_buildings(array_index_affordable_buildings, player, "build");
    int building_ind = array_index_affordable_buildings[decision];
    building_t *building = init_building(array_buildings, position, player_i, building_ind, building_index);
    resource_sub(player->resources, building->value, player->resources);
    resource_add(player->resources, building->earns, player->resources);
    place_building(board, position, building);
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
        if (current_player->is_eliminated == 1) continue;
        unsigned int total_to_pay[NUM_RESOURCES] = {0};

        for (unsigned int i = current_player->num_free_workers; i < num_workers; i++)
        {
            worker_t *worker = &current_player->workers[i];
            resource_add(total_to_pay, worker->maintenance_cost, total_to_pay);
            struct position_t *worker_position = worker->position;
            if (worker_position != NULL) {
                cell_t *worker_cell = &board->grid[PX(worker_position)][PY(worker_position)];
                if (worker_cell->type == BUILDING) continue;
                worker_cell->type = EMPTY;
                worker_cell->data = NULL;
            }
        }
        current_player->num_free_workers = num_workers;
        if (!resource_le_than(total_to_pay, current_player->resources))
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

//--------------------------------------------------------- Achievement 2 ---------------------------------------------------------//
int explore_cluster(int current_mine, mine_t mines[MAX_POSITIONS / 4], int visited[MAX_POSITIONS / 4]) {
    if (visited[current_mine]) return 0;  

    visited[current_mine] = 1;  
    int size = 1;  

    struct position_t *neighbors[MAX_NEIGHBORS] = {NULL};
    list_neighbors(mines[current_mine].position, neighbors);

    for (int i = 0; i < MAX_NEIGHBORS; i++) {
        if (neighbors[i] && !is_valid_position(neighbors[i])) break;  

        for (int j = 0; j < MAX_POSITIONS / 4; j++) {
            if (!visited[j] &&
                PX(mines[j].position) == PX(neighbors[i]) &&
                PY(mines[j].position) == PY(neighbors[i]) && mines[j].position != NULL) {
                size += explore_cluster(j, mines, visited);
            }
        }
    }
    return size;
}

int clusters_cost(mine_t mines[MAX_POSITIONS / 4]) {
    int visited[MAX_POSITIONS / 4] = {0};  
    int cost = 0;

    for (int i = 0; i < MAX_POSITIONS / 4; i++) {
        if (!visited[i]) {  
            int cluster_size = explore_cluster(i, mines, visited);
            if (cluster_size >= 2) {
                cost += cluster_size * cluster_size;
            }
        }
    }
    return cost;
}

void remove_mine(board_t *board, struct position_t *position) {
    cell_t *cell = &board->grid[PX(position)][PY(position)];
    cell->type = EMPTY;
    cell->data = NULL;
}

void optimized_init_mines(board_t *board, mine_t mines[MAX_POSITIONS / 4]) 
{
    for (int i = 0; i < MAX_POSITIONS / 4; i++) {
        for (int j = 0; j < NUM_RESOURCES; j++) {
            mines[i].resources[j] = 0;
        } 
    }

    int num_mines = MAX_POSITIONS / 4;
    int mines_placed = 0;
    int invalid_mine_position[MAX_X][MAX_Y] = {0};
    int count_invalid = 0;

    enum resource_t mine_types[4] = {CORN, FISH, WOOD, STONE};
    int mine_type_index = 0;

    while (mines_placed < num_mines)
    {   
        if (count_invalid == MAX_POSITIONS) {
            //printf("Toutes les positions sont invalides\n");
            for (int target_cluster_size = 2; target_cluster_size <= (MAX_POSITIONS / 4); target_cluster_size++) {
                for (int j = 0; j < mines_placed; j++) {
                    if (mines_placed == num_mines) {
                        return;
                    }

                    struct position_t *current_position = mines[j].position;
                    struct position_t *neighbors[MAX_NEIGHBORS] = {NULL};
                    list_neighbors(current_position, neighbors);

                    for (int k = 0; k < MAX_NEIGHBORS; k++) {
                        if (neighbors[k] != NULL && board->grid[PX(neighbors[k])][PY(neighbors[k])].type == EMPTY) {
                            mine_t *mine = &mines[mines_placed];
                            mine->type = mine_types[mine_type_index];
                            mine->resources[mine_types[mine_type_index]] = 1;
                            mine->position = neighbors[k];
                            place_mine(board, neighbors[k], mine);

                            int visited[MAX_POSITIONS / 4] = {0};
                            if (mines[mines_placed].position == NULL) {
                                continue;
                            }
                            int cluster_size = explore_cluster(mines_placed, mines, visited);

                            if (cluster_size == target_cluster_size) {
                                mines_placed++;
                                mine_type_index = (mine_type_index + 1) % 4;
                                break; 
                            } else {
                                remove_mine(board, neighbors[k]); 
                            }
                        }
                    }
                }
            }  
        } 
        //----Version basique ( place les mines jusqu'à atteindre count_invalid == MAX_POSITIONS puis place le reste aléatoirement )------//
        /*
        if (count_invalid == MAX_POSITIONS) {
            printf("Toutes les positions sont invalides\n"); 
            for (int i = mines_placed; i < num_mines; i++) {
                struct position_t *p;
                do {
                    p = POS(rand() % MAX_X, rand() % MAX_Y);
                } while (board->grid[PX(p)][PY(p)].type != EMPTY);
                mine_t *mine = &mines[mines_placed];
                mine->type = mine_types[mine_type_index];
                mine->resources[mine_types[mine_type_index]] = 1;
                mine->position = p;
                place_mine(board, p, mine);

                mines_placed++;

                mine_type_index = (mine_type_index + 1) % 4;
            }
            return;
        }
        */
        //--------------------------------------------------------------------//
        struct position_t *position;
        do {
            position = POS(rand() % MAX_X, rand() % MAX_Y);
            if (position == NULL || PX(position) >= MAX_X || PY(position) >= MAX_Y) {
                continue; 
            }
        } while (invalid_mine_position[PX(position)][PY(position)] == 1 || board->grid[PX(position)][PY(position)].type != EMPTY);


        if (invalid_mine_position[PX(position)][PY(position)] == 1 || board->grid[PX(position)][PY(position)].type != EMPTY) {
            continue; 
        }

        struct position_t *neighbors[MAX_NEIGHBORS] = {NULL};
        list_neighbors(position, neighbors);   

        invalid_mine_position[PX(position)][PY(position)] = 1;  
        count_invalid++;

        for (int i = 0; i < MAX_NEIGHBORS; i++) {
            if (neighbors[i] != NULL && is_valid_position(neighbors[i]) && PX(neighbors[i]) < MAX_X && PY(neighbors[i]) < MAX_Y && invalid_mine_position[PX(neighbors[i])][PY(neighbors[i])] == 0) {
                invalid_mine_position[PX(neighbors[i])][PY(neighbors[i])] = 1;  
                count_invalid++;
            }
        }
        //printf("(%d, %d)\n", PX(position), PY(position));
        mine_t *mine = &mines[mines_placed];
        mine->type = mine_types[mine_type_index];
        mine->resources[mine_types[mine_type_index]] = 1;
        mine->position = position;
        if (mine->position == NULL) return;
        place_mine(board, position, mine);

        mines_placed++;

        mine_type_index = (mine_type_index + 1) % 4;
        if (mines_placed == num_mines)
        {
            return;
        }
    }
}

//---------------------------------------------------------------------------------------------------------------------------------//

//--------------------------------------------------------- Achievement 3 ---------------------------------------------------------//
void remove_resource(unsigned int reserves[][NUM_RESOURCES], int k, int *count) {
  for (int i = k; i < (*count)-1; i++) copy_array(reserves[i], reserves[i + 1]);
}

void take_resources(board_t *board, struct position_t *position, unsigned int resources_collected[NUM_RESOURCES]) {
    struct position_t *neighbors[MAX_NEIGHBORS];
    list_neighbors(position, neighbors);
    for (int i = 0; i < MAX_NEIGHBORS; i++)
    {
        struct position_t *neighbor = neighbors[i];
        if (neighbor == NULL) continue; 
        if (!is_valid_position(neighbor)) continue;
        cell_t *neighbor_cell = &board->grid[PX(neighbor)][PY(neighbor)];
        if (neighbor_cell->type == MINE)
        for (int j = 0; j < NUM_RESOURCES; j++) {
            resources_collected[j] += ((mine_t *)neighbor_cell->data)->resources[j];
        }
    }
}

int compare_resources(unsigned int resource1[NUM_RESOURCES], unsigned int resource2[NUM_RESOURCES]) {
    if (resource_le_than(resource1, resource2)) return 1; // if resource 1 <= resource 2
    if (resource_le_than(resource2, resource1)) return -1; // if resource 2 < resource 1
    return 0; // resource 1 and resource 2 are incomparable
}

void copy_combination(int * destination, int * source, int size){
    for(int i = 0; i < size; i++) destination[i] = source[i];
}

void remove_combination(int combinaisons[][MAX_POSITIONS],int k,int count,int n) {
    for(int i = k ; i < (count-1); i++) copy_combination(combinaisons[i],combinaisons[i+1],n);
}

void handle_new_vector_max(board_t *board, struct position_t *max_positions[MAX_POSITIONS], unsigned int reserves[][NUM_RESOURCES], int combinaisons[][MAX_POSITIONS], int bool_array[], int size_of_max_positions, int *count) {
    unsigned int total_position_resources[NUM_RESOURCES] = {0};
    for (int i = 0; i < size_of_max_positions; i++) {
        if (bool_array[i]) take_resources(board, max_positions[i], total_position_resources);
    }

    int already_placed = 0;
    int comparable = 0;
    int res;
    for (int k = 0; k < (*count); k++) {
        res = compare_resources(total_position_resources, reserves[k]);
        if (res == -1) {
            comparable = 1;
            if (already_placed) {
                printf("Vector resources %d is deleted\n",k);
                printf("\nk: %d  count:  %d****\n",k,*count);
                remove_resource(reserves,k,count);
                remove_combination(combinaisons,k,*count,size_of_max_positions);
                k--;
                (*count)--;
                printf("k: %d  The count is:  %d\n",k,*count);
            } else {
                already_placed = 1;
                printf("\nVector resources %d is replaced--------------------------------\n",k);
                copy_array(reserves[k], total_position_resources);
                copy_combination(combinaisons[k],bool_array,size_of_max_positions);
            }
            continue;
        } else if (res == 1) {
            comparable = 1;
            continue;
        }
    }
    if (comparable == 0) {
        copy_array(reserves[*count], total_position_resources);
        copy_combination(combinaisons[*count],bool_array,size_of_max_positions);
        *count += 1;
        //printf("\nPosition added , count : %d", *count);
    }
}

void positions_to_reserves(board_t *board, struct position_t *max_positions[MAX_POSITIONS], unsigned int reserves[][NUM_RESOURCES], int combinaisons[][MAX_POSITIONS], int bool_array[], int size_of_max_positions, int num_workers, int size_of_combinaison, int start, int *count) {
    if (size_of_combinaison == num_workers) {
        printf("\nTreating the combination :\n");
        for (int i = 0; i < size_of_max_positions; i++) printf(" %d ", bool_array[i]);
        handle_new_vector_max(board, max_positions, reserves, combinaisons, bool_array, size_of_max_positions, count);
        printf("\ncount here is : %d \n", *count);
        return;
    }
    for (int i = start; i < size_of_max_positions; i++) {
        bool_array[i] = 1;
        positions_to_reserves(board, max_positions, reserves, combinaisons,bool_array, size_of_max_positions, num_workers, size_of_combinaison + 1, i + 1, count);
        bool_array[i] = 0;
    }
}

int is_in_old_max_positions(struct position_t *old_max_positions[MAX_POSITIONS], struct position_t *position) {
    int i = 0;
    while (old_max_positions[i] != NULL) {
        if (old_max_positions[i] == position)
        return 1;
        i++;
    }
    return 0;
}

int compare_positions(board_t *board, struct position_t *position1, struct position_t *position2) {
    unsigned int resources_collected1[NUM_RESOURCES];
    unsigned int resources_collected2[NUM_RESOURCES];
    memset(resources_collected1, 0, NUM_RESOURCES * sizeof(int));
    memset(resources_collected2, 0, NUM_RESOURCES * sizeof(int));
    take_resources(board, position1, resources_collected1);
    take_resources(board, position2, resources_collected2);
    if (resource_le_than(resources_collected1, resources_collected2) && resource_le_than(resources_collected2, resources_collected1)) return 2; // The positions resources are equal
    if (resource_le_than(resources_collected1, resources_collected2)) return 1; // Resources of position 1 are less (strict) than position 2
    if (resource_le_than(resources_collected2, resources_collected1)) return -1; // Resources of position 2 are less (strict) than position 1
    return 0; // Resources of position1 and position2 are incomparable
}

int inf_position(board_t *board, struct position_t *new_max_positions[MAX_POSITIONS], int num_inf,int index_inf_positions[MAX_POSITIONS],int num_workers) {
    if (num_inf == 1) return index_inf_positions[0];
    int max_pos_bigger = 0;
    int ind_max_pos_bigger = 0;
    for(int i = 0; i < num_inf; i++){
        int positions_bigger = 0;
        for(int j = 0; j < num_inf; j++) {
        int res = compare_positions(board,new_max_positions[index_inf_positions[i]],new_max_positions[index_inf_positions[j]]);
        if (res == 1 || res == 2) positions_bigger++;
        }
        if (positions_bigger == num_inf) return index_inf_positions[i];
        if (positions_bigger >= max_pos_bigger){
        max_pos_bigger = positions_bigger;
        ind_max_pos_bigger = i;
        }
    }
    if (max_pos_bigger >= num_workers) return index_inf_positions[ind_max_pos_bigger];
    return -1;
}

int complete_max_positions(board_t *board, struct position_t *old_max_positions[MAX_POSITIONS], struct position_t *new_max_positions[MAX_POSITIONS], int num_workers) {
    int count = 0;
    int res;
    for (int i = 0; i < MAX_X; i++) {
        for (int j = 0; j < MAX_Y; j++) {
        struct position_t *p = POS(i, j);
        if (board->grid[i][j].type != EMPTY || is_in_old_max_positions(old_max_positions, p)) continue;

        int comparable = 0;
        int nb_sup=0;
        int nb_inf=0;
        int ind_inf[MAX_POSITIONS]={0}; 

        for (int k = 0; k < count; k++) {
            res = compare_positions(board, p, new_max_positions[k]);
            if (res == -1 || res == 2) {
                comparable = 1;
                ind_inf[nb_inf++]=k;
                continue;
            } else if (res == 1) {
                nb_sup++;
                comparable = 1;
                continue;
            }
        }
        if (comparable == 0 || (nb_inf + nb_sup)<num_workers) new_max_positions[count++] = p;
        else if (nb_inf) {
            int l = inf_position(board,new_max_positions,nb_inf,ind_inf,num_workers);
            if (l!=-1) new_max_positions[l]=p;
            else new_max_positions[count++] = p;
        } 
        for(int i = 0 ; i<count ; i++) printf(" (%d,%d) ",PX(new_max_positions[i]),PY(new_max_positions[i]));
        printf("\n");  
        }
    }
    new_max_positions[count] = NULL;
    return count;
}

int max_positions(board_t *board, struct position_t *max_positions[MAX_POSITIONS], int num_workers) {
    int count = 0;
    struct position_t *new[MAX_POSITIONS] = {NULL};
    while (count < num_workers) {
        int x = complete_max_positions(board, max_positions, new, num_workers);
        for (int i = 0; i < x; i++) {
        printf("(%d,%d) ", PX(new[i]), PY(new[i]));
        max_positions[i + count] = new[i];
        }
        count += x;
        max_positions[count] = NULL;
    }
    return count;
}

//---------------------------------------------------------------------------------------------------------------------------------//

//--------------------------------------------------------- Achievement 4 ---------------------------------------------------------//
void explore_connected_buildings(struct position_t *current_building_position, board_t *board, int visited[MAX_X][MAX_Y], int *size) {
    if (current_building_position == NULL) {
        //fprintf(stderr, "Erreur : current_building_position est NULL\n");
        return;
    }

    if ((uintptr_t)current_building_position & 0x7) {
        //fprintf(stderr, "Erreur : current_building_position a une adresse invalide (%p)\n", current_building_position);
        return;
    }
    int x = PX(current_building_position); 
    int y = PY(current_building_position);  

    if (visited[x][y]) {
        return;  
    }

    visited[x][y] = 1;

    (*size)++;

    struct position_t *neighbors[MAX_NEIGHBORS] = {NULL};
    list_neighbors(current_building_position, neighbors);

    for (int i = 0; i < MAX_NEIGHBORS; i++) {
        if (neighbors[i] != NULL) {
            int nx = PX(neighbors[i]);
            int ny = PY(neighbors[i]);

            if (board->grid[nx][ny].type == BUILDING && !visited[nx][ny]) {
                explore_connected_buildings(neighbors[i], board, visited, size);  
            }
        }
    }
}

int count_connected_buildings(struct position_t *building_position, board_t *board) {
    int size = 0;

    int visited[MAX_X][MAX_Y];
    for (int i = 0; i < MAX_X; i++) {
        for (int j = 0; j < MAX_Y; j++) {
            visited[i][j] = 0;  
        }
    }

    explore_connected_buildings(building_position, board, visited, &size);

    return size;
}

void explore_player_connected_buildings(player_t *player, struct position_t *current_building_position, board_t *board, int visited[MAX_X][MAX_Y], int *size) {
    if (current_building_position == NULL) {
        //fprintf(stderr, "Erreur : current_building_position est NULL\n");
        return;
    }

    if ((uintptr_t)current_building_position & 0x7) {
        //fprintf(stderr, "Erreur : current_building_position a une adresse invalide (%p)\n", current_building_position);
        return;
    }

    int x = PX(current_building_position); 
    int y = PY(current_building_position);  

    if (visited[x][y]) {
        return;  
    }

    visited[x][y] = 1;

    (*size)++;

    struct position_t *neighbors[MAX_NEIGHBORS] = {NULL};
    list_neighbors(current_building_position, neighbors);

    for (int i = 0; i < MAX_NEIGHBORS; i++) {
        if (neighbors[i] != NULL) {
            int nx = PX(neighbors[i]);
            int ny = PY(neighbors[i]);

            if (board->grid[nx][ny].type == BUILDING && !visited[nx][ny] && (player->player_index == ((building_t *)(board->grid[nx][ny].data))->player_index)) {
                explore_player_connected_buildings(player, neighbors[i], board, visited, size);  
            }
        }
    }
}

int count_player_connected_buildings(player_t *player, struct position_t *building_position, board_t *board) {
    int size = 0;

    int visited[MAX_X][MAX_Y];
    for (int i = 0; i < MAX_X; i++) {
        for (int j = 0; j < MAX_Y; j++) {
            visited[i][j] = 0;  
        }
    }

    explore_player_connected_buildings(player, building_position, board, visited, &size);

    return size;
}

void objectives(board_t *board, player_t players[MAX_PLAYERS], int num_workers, int num_players) {
    for (int i = 0; i < num_players; i++) {
        int gold = 0;
        player_t *player = &players[i];
        if (player->is_eliminated == 1) continue;
        if (player->num_buildings > (unsigned int)num_workers) gold += 3;

        int count_buildings_corn = 0;
        for (unsigned int j = 0; j < player->num_buildings; j++) {
            building_t *building = player->buildings[j];
            if (building == NULL) break;
            if (building->supplies[1] > 0 ) count_buildings_corn++;
        }
        if (count_buildings_corn >= 2) gold += 2;

        for (unsigned int j = 0; j < player->num_buildings; j++) {
            building_t *building = player->buildings[j];
            if (building == NULL || building->position == NULL || player->num_buildings == 0) break;
            int connected = count_player_connected_buildings(player, building->position, board);
            if (connected >= 3) gold += 2;
		}
        printf("Player %s%s%s got %d gold for accomplishing objectives\n", color_start(player->color), color_to_string(player->color), color_stop(), gold);
    }
}

void building_powers(board_t *board, player_t players[MAX_PLAYERS], int num_players) {
    for (int i = 0; i < num_players; i++) {
        int gold = 0;
        player_t *player = &players[i];
        if (player == NULL) continue;
        if (player->is_eliminated == 1) continue;
        for (int j = 0; j < MAX_BUILDINGS_PER_PLAYER; j++) {
            building_t *building = player->buildings[j];
            if (building == NULL || building->position == NULL || player->num_buildings == 0) break;
            if (strcmp(building->name, "Cathedral") == 0) {
                struct position_t *position = building->position;
                struct position_t *neighbors[MAX_NEIGHBORS] = {NULL};
                list_neighbors(position, neighbors);
                for (int k = 0; k < MAX_NEIGHBORS; k++) {
                    if (neighbors[k]!= NULL && board->grid[PX(neighbors[k])][PY(neighbors[k])].type == WORKER) {
                        gold++;
                    }
                }
            }
            if (strcmp(building->name, "Castle") == 0) {
                gold += count_connected_buildings(building->position, board) - 1;
            }
            if (strcmp(building->name, "Tour") == 0) {
                struct position_t *position = building->position;
                struct position_t *neighbors[MAX_NEIGHBORS] = {NULL};
                list_neighbors(position, neighbors);
                for (int k = 0; k < MAX_NEIGHBORS; k++) {
                    if (neighbors[k]!= NULL && board->grid[PX(neighbors[k])][PY(neighbors[k])].type == EMPTY) {
                        gold++;
                    }
                }
            }
        }
        printf("Player %s%s%s got %d gold due to buildings powers\n", color_start(player->color), color_to_string(player->color), color_stop(), gold);
    }
}

//---------------------------------------------------------------------------------------------------------------------------------//


void game_loop(board_t *board, int num_players, int c)
{
    int N = MAX_X * MAX_Y;
    int num_workers = MIN(MAX_WORKERS_PER_PLAYER, (N / 3) / num_players);
    if (c == 3) {
        init_board_infernal(board);
    } else {
        init_board(board);
    }
    mine_t mines[MAX_POSITIONS/4];
    //init_mines(board, mines); 
    optimized_init_mines(board, mines); // For achievement 2
    printf("-----------------------------Game starting!-----------------------------\n");
    //struct position_t *mini_positions[MAX_POSITIONS];
    //minimal_positions(board, mini_positions, num_workers);
    player_t array_players[MAX_PLAYERS];
    init_players(num_players, num_workers, array_players);
    int cost = clusters_cost(mines);
    printf("Cost of mine: %d\n", cost);
    show_board(board, array_players);  

    // --------------------------------Achievement 3 Optimized ( Treating only positions maximizing resources )-------------------------
    /*
    struct position_t *array_max_positions[MAX_POSITIONS] = {NULL};
    int size_of_max_positions = max_positions(board, array_max_positions, num_workers); 
    printf("\nNumber of positions left: %d\n", size_of_max_positions);
    printf("Number of workers: %d\n", num_workers);   
    unsigned int reserves1[10000][NUM_RESOURCES];
    int combinaisons1[10000][MAX_POSITIONS];
    int bool_combinaisons1[size_of_max_positions];
    memset(bool_combinaisons1, 0, size_of_max_positions * sizeof(int));
    int count1 = 0;
    positions_to_reserves(board, array_max_positions, reserves1, combinaisons1, bool_combinaisons1, size_of_max_positions,  num_workers, 0, 0, &count1);
    for (int a = 0; a < count1; a++) {
        printf("Combinaison n %d\n", a);
        for (int b = 0; b < size_of_max_positions; b++) {
            printf(" %d", combinaisons1[a][b]);
        }
        printf("------For vector resources :");
        for (int c = 0; c < NUM_RESOURCES; c++) {
            printf("%d ", reserves1[a][c]);
        }
        printf("\n");
    }
    */
    //-----------------------------------------------------------------------

    // --------------------------------Achievement 3 Normal ( Treating all combinations of empty positions )-------------------------
    /*
    struct position_t *array_empty_positions[MAX_POSITIONS] = {NULL};
    int size = 0;
    for (int x = 0; x < MAX_X; x++) {
        for (int y = 0; y < MAX_Y; y++) {
            if (board->grid[x][y].type == EMPTY) {
                array_empty_positions[size++] = POS(x, y);
            }
        }
    }

    unsigned int reserves2[10000][NUM_RESOURCES];
    int combinaisons2[10000][MAX_POSITIONS];
    int bool_combinaisons2[size];
    memset(bool_combinaisons2, 0, size * sizeof(int));
    int count2 = 0;
    positions_to_reserves(board, array_empty_positions, reserves2, combinaisons2, bool_combinaisons2, size,  num_workers, 0, 0, &count2);
    printf("num pos : %d\n", size);
    for (int a = 0; a < count2; a++) {
        printf("Combinaison n %d\n", a);
        for (int b = 0; b < size_of_max_positions; b++) {
            printf(" %d", combinaisons2[a][b]);
        }
        printf("------For vector resources :");
        for (int c = 0; c < NUM_RESOURCES; c++) {
            printf("%d ", reserves2[a][c]);
        }
        printf("\n");
    }
    */
    //-----------------------------------------------------------------------

    building_t all_buildings[MAX_BUILDINGS_PER_PLAYER * MAX_PLAYERS];
    unsigned int building_index = 0;
    show_players(array_players, num_players);
    show_workers(array_players, num_players, num_workers);
    player_t *current_player = NULL;
    for (int i = 0; i < NUM_ROUNDS; i++)
    {   
        building_powers(board, array_players, num_players);
        if (remaining_players(num_players, array_players) <= 1)
        {
            break;
        }
        printf("-----------------------------Round %d!-----------------------------\n\n", i + 1);
        printf("Remaining players: %d\n", remaining_players(num_players, array_players));   
        do {
            current_player = get_random_player(num_players, array_players);
        } while (current_player->is_eliminated == 1);
        printf("Remaining empty positions: %d\n", remaining_positions(board));
        while (current_player->num_free_workers != 0 && remaining_positions(board) > 0)
        {
            printf("\nIt's %s%s%s turn\n", color_start(current_player->color), color_to_string(current_player->color), color_stop());
            place_employees_optimal(board, current_player);
            printf("Worker has been placed successfully at position (%d, %d)!\n", PX(current_player->workers[current_player->num_free_workers + 1].position), PY(current_player->workers[current_player->num_free_workers + 1].position));
            int array_index_affordable_buildings[MAX_BUILDINGS_PER_PLAYER];
            struct position_t *position = current_player->workers[current_player->num_free_workers+1].position;
            if (affordable_buildings(array_index_affordable_buildings, current_player, "build") > 0 && player_wishes())
            {
                build_building(all_buildings, array_players, num_players, current_player, board, position, &building_index, 1);
            }
            else
            {
                collect_resources(board, position, current_player, 1);
                activate_buildings(array_players, current_player, board, position, 1);
            }
            //show_board(board, array_players);
            do {
                current_player = next_player(num_players, current_player, array_players);
            } while (current_player->is_eliminated == 1);
        }
        printf("\n");
        reset_board(board, num_players, num_workers, array_players, 1);
        show_players(array_players, num_players);
        show_board(board, array_players);
    }
    objectives(board, array_players, num_workers, num_players);
    show_winner(num_players, array_players);
}