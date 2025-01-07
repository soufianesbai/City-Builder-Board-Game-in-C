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

void test_player(){
  printf("-----------------------Testing player-----------------------\n");
      test_init_players();
    printf("init_players %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    test_can_afford();
    printf("can afford %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    test_next_player();
    printf("next player %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    printf("%s All player tests  passed the test successfully%s\n\n", color_start(GREEN), color_stop());
}
