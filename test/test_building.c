#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "building.h"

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
void test_building(){
    printf("-----------------------Testing building-----------------------\n");
   test_copy_array();
    printf("copy array %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    test_init_building();
    printf("init building %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    printf("test_building passed successfully");
    printf("%s All building passed the test successfully%s\n\n", color_start(GREEN), color_stop());
}
