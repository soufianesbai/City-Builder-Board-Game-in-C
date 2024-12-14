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
    unsigned int destination[NUM_RESOURCES] = {0, 0, 0, 0, 0}; // Initialiser destination à des valeurs par défaut (0)

    copy_array(destination, source);

    for (int i = 0; i < NUM_RESOURCES; i++) {
        assert(destination[i] == source[i]);
    }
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

    assert(mine_count <= MAX_POSITIONS / 4); 
    
    for (int i = 0; i < MAX_POSITIONS / 4 ; i++) {
        //printf("Mine %d, Type: %s, Resource Value: %d Position (%d, %d)\n", i, resource_to_string(mines[i].type), mines[i].resources[mines[i].type], PX(mines[i].position), PY(mines[i].position));
        assert(board.grid[PX(mines[i].position)][PY(mines[i].position)].type == MINE);
        assert(board.grid[PX(mines[i].position)][PY(mines[i].position)].data == &mines[i]);
        assert(mines[i].resources[mines[i].type] == 1); 
    }
}


int main() {
    //---------------------------------------------------------------  Test Worker  ----------------------------------------------------------------//
    test_init_worker();
    printf("init_worker %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    //---------------------------------------------------------------  Test Building  ----------------------------------------------------------------//=
    test_copy_array();
    printf("copy array %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    //---------------------------------------------------------------  Test Player  ----------------------------------------------------------------//
    test_init_players();
    printf("init_players %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    //---------------------------------------------------------------  Test Board  ----------------------------------------------------------------//
    test_init_board();
    printf("init board %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    test_place_mine();
    printf("place mine %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    test_init_mines();
    printf("place mine %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    

    printf("%sAll tests passed!%s\n", color_start(GREEN), color_stop());
    return 0;
}
