#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "color.h"
#include "position.h"
#include "resource.h"
#include "worker.h"
#include "building.h"
#include "player.h"
#include "board.h"

//---------------------------------------------------------------  Test Color  ----------------------------------------------------------------//

//---------------------------------------------------------------  Test Position  ----------------------------------------------------------------//

//---------------------------------------------------------------  Test Resource  ----------------------------------------------------------------//

//---------------------------------------------------------------  Test Worker  ----------------------------------------------------------------//
void test_init_worker() {
    worker_t worker;
    init_worker(&worker);

    int worker_maintenance_cost = 0;
    for (int i = 0; i < NUM_RESOURCES; i++) {
        if (worker.maintenance_cost[i] == 1) {
            worker_maintenance_cost++;
        }
    }
    assert(worker_maintenance_cost == 1);  

    assert(worker.position == NULL);

}
//---------------------------------------------------------------  Test Building  ----------------------------------------------------------------//

void test_copy_array() {
    unsigned int source[NUM_RESOURCES] = {1, 2, 3, 4, 5};
    unsigned int destination[NUM_RESOURCES] = {0, 0, 0, 0, 0}; 

    copy_array(destination, source);

    for (int i = 0; i < NUM_RESOURCES; i++) {
        assert(destination[i] == source[i]);
    }
}

void test_init_building() {
    building_t array_buildings[MAX_BUILDINGS_PER_PLAYER * MAX_PLAYERS];
    struct position_t *position = POS(1, 1);
    unsigned int player_index = 0;
    unsigned int choice_index = 0; 
    unsigned int building_index = 0;

    building_t *new_building = init_building(array_buildings, position, player_index, choice_index, &building_index);
    assert(new_building == &array_buildings[0]); 
    assert(strcmp(new_building->name, "Farm") == 0);          
    assert(new_building->value[3] == 1);             
    assert(new_building->earns[5] == 3);              
    assert(new_building->costs[5] == 1);             
    assert(new_building->supplies[1] == 1);           
    assert(new_building->position == position);             
    assert(new_building->player_index == player_index);       
}
//---------------------------------------------------------------  Test Player  ----------------------------------------------------------------//
void test_init_players() {
    unsigned int num_players = 3;
    unsigned int num_workers = 5;
    player_t array_players[MAX_PLAYERS];

    init_players(num_players, num_workers, array_players);

    unsigned int color_count[MAX_COLORS] = {0};
    for (unsigned int i = 0; i < num_players; i++) {
        color_count[array_players[i].color]++;
    }
    for (unsigned int i = 0; i < MAX_COLORS; i++) {
        assert(color_count[i] <= 1);  
    }

    for (unsigned int i = 0; i < num_players; i++) {
        for (int j = 0; j < NUM_RESOURCES; j++) {
            assert(array_players[i].resources[j] == 0);  
        }
    }

    for (unsigned int i = 0; i < num_players; i++) {
        for (int j = 0; j < MAX_BUILDINGS_PER_PLAYER; j++) {
            assert(array_players[i].buildings[j] == NULL);  
        }
    }

    for (unsigned int i = 0; i < num_players; i++) {
        assert(array_players[i].num_free_workers == num_workers);  
        assert(array_players[i].num_buildings == 0);  
        assert(array_players[i].is_eliminated == 0);  
        assert(array_players[i].player_index == i);  
    }

    for (unsigned int i = 0; i < num_players; i++) {
        for (unsigned int j = 0; j < num_workers; j++) {
            assert(array_players[i].workers[j].position == NULL);  
        }
    }
}

void test_can_afford() {
    player_t player;
    player.num_buildings = 0;
    for (int i = 0; i < NUM_RESOURCES; i++) {
        player.resources[i] = 5; 
    }

    building_t building;
    for (int i = 0; i < NUM_RESOURCES; i++) {
        building.costs[i] = 3; 
        building.value[i] = 2; 
    }
    assert(can_afford(&player, &building, "activate") == 1);

    for (int i = 0; i < NUM_RESOURCES; i++) {
        building.costs[i] = 6; 
    }
    assert(can_afford(&player, &building, "activate") == 0);

    for (int i = 0; i < NUM_RESOURCES; i++) {
        building.costs[i] = 3;
    }

    assert(can_afford(&player, &building, "build") == 1);

    for (int i = 0; i < NUM_RESOURCES; i++) {
        building.value[i] = 6; 
    }
    assert(can_afford(&player, &building, "build") == 0);

    player.num_buildings = MAX_BUILDINGS_PER_PLAYER;
    assert(can_afford(&player, &building, "activate") == 0);
    assert(can_afford(&player, &building, "build") == 0);

    assert(can_afford(&player, &building, "invalid_action") == -1);
}

void test_next_player() {
    unsigned int num_workers = 2;
    unsigned int num_players = 4;  
    player_t array_players[MAX_PLAYERS];

    init_players(num_players, num_workers, array_players);  

    array_players[0].is_eliminated = 0;
    array_players[1].is_eliminated = 0;
    array_players[2].is_eliminated = 1;  
    array_players[3].is_eliminated = 0;

    player_t *current_player = &array_players[0];  
    player_t *next = next_player(num_players, current_player, array_players);
    assert(next == &array_players[1]);  

    current_player = &array_players[1]; 
    next = next_player(num_players, current_player, array_players);
    assert(next == &array_players[3]);  

    current_player = &array_players[3]; 
    next = next_player(num_players, current_player, array_players);
    assert(next == &array_players[0]);  

    array_players[2].is_eliminated = 1;  
    array_players[3].is_eliminated = 1;  
    current_player = &array_players[1];  
    next = next_player(num_players, current_player, array_players);
    assert(next == &array_players[0]);  

    array_players[1].is_eliminated = 1;  
    current_player = &array_players[0];  
    next = next_player(num_players, current_player, array_players);
    assert(next == &array_players[0]);  
}


//---------------------------------------------------------------  Test Board  ----------------------------------------------------------------//

void test_init_board() {
    board_t board;
    init_board(&board);

    for (unsigned int i = 0; i < MAX_X; i++) {
        for (unsigned int j = 0; j < MAX_Y; j++) {
            assert(board.grid[i][j].type == EMPTY); 
            assert(board.grid[i][j].data == NULL); 
            assert(PX(board.grid[i][j].position) == i); 
            assert(PY(board.grid[i][j].position) == j); 
            assert(board.grid[i][j].position == POS(i, j)); 
        }
    }
}

void test_place_mine() {
    board_t board;
    init_board(&board);
    struct position_t *position = POS(2, 2);
    mine_t mine;
    place_mine(&board, position, &mine);
    assert(board.grid[2][2].type == MINE); 
    assert(board.grid[2][2].data == &mine); 
}

void test_init_mines() {
    board_t board;
    init_board(&board);
    mine_t mines[MAX_POSITIONS/4];
    init_mines(&board, mines);
    

    int mine_count = 0;
    for (int i = 0; i < MAX_X; i++) {
        for (int j = 0; j < MAX_Y; j++) {
            if (board.grid[i][j].type == MINE) {
                mine_count++;
            }
        }
    }
    /*
    for (int i = 0; i < mine_count; i++) {
        for (int j = 0; j < NUM_RESOURCES; j++) {
            printf("Mine %d resoource %s est : %d\n", i, resource_to_string(j), mines[i].resources[j]);
        }
    }
    */
    assert(mine_count <= MAX_POSITIONS / 4); 
    
    for (int i = 0; i < MAX_POSITIONS / 4 ; i++) {
        //printf("Mine %d, Type: %s, Resource Value: %d Position (%d, %d)\n", i, resource_to_string(mines[i].type), mines[i].resources[mines[i].type], PX(mines[i].position), PY(mines[i].position));
        assert(board.grid[PX(mines[i].position)][PY(mines[i].position)].type == MINE);
        assert(board.grid[PX(mines[i].position)][PY(mines[i].position)].data == &mines[i]);
        assert(mines[i].resources[mines[i].type] == 1); 
    }
}

void test_place_worker() {
    board_t board;
    init_board(&board);

    struct position_t *position = POS(2, 2);
    worker_t worker = {{1, 2, 3, 4, 5, 6}, position};

    place_worker(&board, position, &worker);

    assert(board.grid[2][2].type == WORKER);
    assert(board.grid[2][2].data == &worker);
    assert(worker.position == position);
}

void test_total_resources_and_place_employees_optimal() {
    board_t board;
    init_board(&board);
    mine_t mines[3];
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < NUM_RESOURCES; j++) {
            mines[i].resources[j] = 0;
        }
    }
    mines[0].type = 1;
    //printf("Mine 1 type : %s\n", resource_to_string(mines[0].type));
    mines[0].resources[1] = 1;
    //printf("Mine resource : %d at %s\n", mines[0].resources[mines[0].type], resource_to_string(mines[0].type));
    mines[0].position = POS(2, 2);
    //printf("Mine position (%d, %d) %d\n", PX(mines[0].position), PY(mines[0].position), mines[0].position == POS(2, 2));
    place_mine(&board, mines[0].position, &mines[0]);
    mines[1].type = 2; 
    //printf("Mine 2 type : %s\n", resource_to_string(mines[1].type));
    mines[1].resources[2] = 1;
    //printf("Mine resource : %d at %s\n", mines[1].resources[mines[1].type], resource_to_string(mines[1].type));
    mines[1].position = POS(2, 1);
    //printf("Mine position (%d, %d) %d\n", PX(mines[1].position), PY(mines[1].position), mines[1].position == POS(2, 1));
    place_mine(&board, mines[1].position, &mines[1]);
    mines[2].type = 3;
    //printf("Mine 3 type : %s\n", resource_to_string(mines[2].type));
    mines[2].resources[3] = 1;
    //printf("Mine resource : %d at %s\n", mines[2].resources[mines[2].type], resource_to_string(mines[2].type));
    mines[2].position = POS(1, 2);
    //printf("Mine position (%d, %d) %d\n", PX(mines[2].position), PY(mines[2].position), mines[2].position == POS(1, 2));
    place_mine(&board, mines[2].position, &mines[2]);
    //show_board(&board);
    struct position_t *test_position = POS(1, 1);
    unsigned int total = total_resources(test_position, &board);

    unsigned int expected_total = 3; 

    assert(total == expected_total);

    unsigned int num_players = 3;
    unsigned int num_workers = 5;
    player_t array_players[MAX_PLAYERS];
    init_players(num_players, num_workers, array_players);
    player_t *player = &array_players[0];
    place_employees_optimal(&board, player);

    assert(board.grid[1][1].type == WORKER);
    assert(board.grid[1][1].data == &player->workers[player->num_free_workers+1]);
}

void test_place_building() {
    board_t board;
    init_board(&board);  

    building_t building;
    strcpy(building.name, "Test Building");
    for (int i = 0; i < NUM_RESOURCES; i++) {
        building.value[i] = 5;
        building.earns[i] = 2;
        building.costs[i] = 3;
        building.supplies[i] = 4;
    }
    building.position = NULL;
    building.player_index = 0;

    struct position_t *position = POS(1, 1);

    place_building(&board, position, &building);

    assert(board.grid[PX(position)][PY(position)].type == BUILDING);
    
    building_t *placed_building = board.grid[PX(position)][PY(position)].data;
    assert(placed_building != NULL);
    assert(strcmp(placed_building->name, "Test Building") == 0);
    for (int i = 0; i < NUM_RESOURCES; i++) {
        assert(placed_building->value[i] == 5);
        assert(placed_building->earns[i] == 2);
        assert(placed_building->costs[i] == 3);
        assert(placed_building->supplies[i] == 4);
    }
    assert(placed_building->player_index == 0);

    assert(placed_building->position == position);
}

void test_collect_resources() {
    board_t board;
    init_board(&board);

    player_t player;
    player.color = 1;  
    for (int i = 0; i < NUM_RESOURCES; i++) {
        player.resources[i] = 0;  
    }

    mine_t mine;
    mine.type = 0; 
    for (int i = 0; i < NUM_RESOURCES; i++) {
        mine.resources[i] = 2;  
    }
    struct position_t *mine_position = POS(1, 1);
    place_mine(&board, mine_position, &mine);

    struct position_t *player_position1 = POS(1, 0);

    collect_resources(&board, player_position1, &player, 0);

    assert(player.resources[mine.type] == 2);  

    struct position_t *player_position2 = POS(3, 2);

    for (int i = 0; i < NUM_RESOURCES; i++) {
        player.resources[i] = 0;
    }
    collect_resources(&board, player_position2, &player, 0);
    assert(player.resources[mine.type] == 0);
}

void test_remaining_positions() {
    board_t board;
    init_board(&board);

    int total_empty = remaining_positions(&board);
    assert(total_empty == MAX_X * MAX_Y);  

    building_t building;
    mine_t mine;

    struct position_t *building_position = POS(0, 0);
    place_building(&board, building_position, &building);

    struct position_t *mine_position = POS(1, 0);
    place_mine(&board, mine_position, &mine);

    total_empty = remaining_positions(&board);
    assert(total_empty == (MAX_X * MAX_Y - 2)); 

    place_building(&board, POS(2, 2), &building);

    total_empty = remaining_positions(&board);
    assert(total_empty == (MAX_X * MAX_Y - 3));   

    for (int x = 0; x < MAX_X; x++) {
        for (int y = 0; y < MAX_Y; y++) {
            struct position_t *pos = POS(x, y);
            place_building(&board, pos, &building);
        }
    }

    total_empty = remaining_positions(&board);
    assert(total_empty == 0);  
}

void test_reset_board() {
    board_t board;
    init_board(&board);
    player_t array_players[MAX_PLAYERS];
    unsigned int num_players = 2; 
    unsigned int num_workers = 2; 
    init_players(num_players, num_workers, array_players); 

    for (unsigned int i = 0; i < num_workers; i++) {
        for (unsigned int j = 0; j < NUM_RESOURCES; j++) {
            array_players[0].workers[i].maintenance_cost[j] = 0;
            array_players[1].workers[i].maintenance_cost[j] = 0;
        }
    }
    array_players[0].resources[WOOD] = 100; 
    array_players[0].resources[STONE] = 100; 
    array_players[1].resources[WOOD] = 50; 
    array_players[1].resources[STONE] = 50; 

    array_players[0].workers[1].maintenance_cost[WOOD] = 30;
    array_players[0].workers[1].maintenance_cost[STONE] = 30;
    array_players[1].workers[1].maintenance_cost[WOOD] = 60;
    array_players[1].workers[1].maintenance_cost[STONE] = 60;
    
    array_players[0].num_free_workers--;
    array_players[1].num_free_workers--;
    array_players[1].num_buildings = 1;
    reset_board(&board, num_players, num_workers, array_players, 0);

    assert(array_players[0].resources[WOOD] == 70); 
    assert(array_players[0].resources[STONE] == 70);  
    assert(array_players[1].is_eliminated == 1);
    assert(array_players[1].num_buildings == 0);
    

    reset_board(&board, num_players, num_workers, array_players, 0);

      

    assert(array_players[0].is_eliminated == 0);  
    assert(array_players[0].resources[WOOD] == 70);  
    assert(array_players[0].resources[STONE] == 70);  

    for (unsigned int i = 0; i < num_workers; i++) {
        assert(array_players[0].workers[i].position == NULL);  
    }

    reset_board(&board, num_players, num_workers, array_players, 0);

    for (unsigned int i = 0; i < num_workers; i++) {
        assert(array_players[1].workers[i].position == NULL);  
    }
}

void test_activate_buildings() {
    board_t board;
    init_board(&board);

    unsigned int num_players = 2;
    unsigned int num_workers = 2;
    player_t array_players[MAX_PLAYERS];
    init_players(num_players, num_workers, array_players);

    player_t *activating_player = &array_players[0];
    player_t *building_owner = &array_players[1];

    for (int i = 0; i < NUM_RESOURCES; i++) {
        activating_player->resources[i] = 2; 
        building_owner->resources[i] = 0;    
    }

    struct position_t *worker_position = POS(2, 2);
    activating_player->workers[0].position = worker_position;

    struct position_t *building_position = POS(1, 1);
    building_t building;
    strcpy(building.name, "Farm");
    building.player_index = 1; 
    for (int i = 0; i < NUM_RESOURCES; i++) {
        building.costs[i] = 1;   
        building.supplies[i] = 2; 
    }
    place_building(&board, building_position, &building);
    activate_buildings(array_players, activating_player, &board, worker_position, 0);
    for (int i = 0; i < NUM_RESOURCES; i++) {
        assert(activating_player->resources[i] == 3);

        assert(building_owner->resources[i] == 1);
    }
}

void test_build_building() {
    unsigned int num_players = 2;
    unsigned int num_workers = 3;
    building_t array_buildings[MAX_BUILDINGS_PER_PLAYER * MAX_PLAYERS];
    player_t players[MAX_PLAYERS];
    board_t board;
    init_board(&board);
    init_players(num_players, num_workers, players);

    player_t *test_player = &players[0];
    for (int i = 0; i < NUM_RESOURCES; i++) { 
        test_player->resources[i] = 10;
    }

    struct position_t *position = POS(1, 1);

    assert(board.grid[PX(position)][PY(position)].type == EMPTY);
    assert(test_player->num_buildings == 0);

    unsigned int building_index = 0;

    build_building(array_buildings, players, num_players, test_player, &board, position, &building_index, 0);

    assert(test_player->num_buildings == 1);
    building_t *new_building = test_player->buildings[0];
    assert(new_building != NULL);
    assert(PX(new_building->position) == PX(position) && PY(new_building->position) == PY(position));
    assert(board.grid[PX(position)][PY(position)].type == BUILDING);
}




int main() {
    //---------------------------------------------------------------  Test Worker  ----------------------------------------------------------------//
    test_init_worker();
    printf("init_worker %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    //---------------------------------------------------------------  Test Building  ----------------------------------------------------------------//=
    test_copy_array();
    printf("copy array %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    test_init_building();
    printf("init building %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    //---------------------------------------------------------------  Test Player  ----------------------------------------------------------------//
    test_init_players();
    printf("init_players %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    test_can_afford();
    printf("can afford %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    test_next_player();
    printf("next player %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    //---------------------------------------------------------------  Test Board  ----------------------------------------------------------------//
    test_init_board();
    printf("init board %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    test_place_mine();
    printf("place mine %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    test_init_mines();
    printf("init_mines %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    test_place_worker();
    printf("place worker %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    test_total_resources_and_place_employees_optimal();
    printf("total resources and place employees optimal %spassed the test successfully%s\n", color_start(GREEN), color_stop()); 
    test_place_building();
    printf("place building %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    test_collect_resources();
    printf("collect resources %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    test_remaining_positions();
    printf("remaining positions %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    test_reset_board();
    printf("reset board %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    test_activate_buildings();
    printf("activate buildings %spassed the test successfully%s\n", color_start(GREEN), color_stop()); 
    test_build_building();
    printf("build building %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    
    printf("%sAll tests passed!%s\n", color_start(GREEN), color_stop());
    return 0;
}
