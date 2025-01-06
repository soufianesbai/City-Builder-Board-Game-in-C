#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "color.h"
#include "position.h"
#include "resource.h"
#include "building.h"

static building_t buildings[7] = {
    {"Farm", {0, 0, 0, 1, 0, 0}, {0, 0, 0, 0, 0, 3}, {0, 0, 0, 0, 0, 1}, {0, 1, 0, 0, 0, 0}, NULL, -1},
    {"Sawmill", {0, 0, 0, 2, 0, 0}, {0, 0, 0, 0, 0, 4}, {0, 0, 0, 0, 0, 1}, {0, 0, 0, 3, 0, 0}, NULL, -1},
    {"Pontoon", {0, 0, 0, 3, 0, 0}, {0, 0, 0, 0, 0, 5}, {0, 0, 0, 0, 0, 1}, {0, 0, 2, 0, 0, 0}, NULL, -1},
    {"Quarry", {0, 0, 0, 3, 0, 0}, {0, 0, 0, 0, 0, 5}, {0, 0, 0, 0, 0, 2}, {0, 0, 0, 0, 2, 0}, NULL, -1},
    {"Cathedral", {0, 0, 0, 0, 4, 2}, {0, 4, 4, 4, 0, 0}, {0, 2, 2, 2, 2, 0}, {0, 1, 1, 1, 1, 0}, NULL, -1},
    {"Castle", {0, 0, 0, 4, 0, 2}, {0, 4, 4, 0, 4, 0}, {0, 2, 2, 2, 2, 0}, {0, 1, 1, 1, 1, 0}, NULL, -1},
    {"Tower", {0, 0, 4, 0, 0, 2}, {0, 4, 0, 4, 4, 0}, {0, 2, 2, 2, 2, 0}, {0, 1, 1, 1, 1, 0}, NULL, -1}
};

void copy_array(unsigned int destination[NUM_RESOURCES], unsigned int source[NUM_RESOURCES]) {
    for (int i = 0; i < NUM_RESOURCES; i++)
    {
        destination[i] = source[i];
    }
}

building_t *init_building(building_t array_buildings[MAX_BUILDINGS_PER_PLAYER * MAX_PLAYERS], struct position_t *position, unsigned int player_ind, unsigned int choice_index, unsigned int *building_index) {
    //printf("Index : %d, position (%d, %d) player_ind = %d, building_index = %d\n", choice_index, PX(position), PY(position), player_ind, *building_index);
    strcpy(array_buildings[*building_index].name, buildings[choice_index].name);
    copy_array(array_buildings[*building_index].value, buildings[choice_index].value);
    copy_array(array_buildings[*building_index].earns, buildings[choice_index].earns);
    copy_array(array_buildings[*building_index].costs, buildings[choice_index].costs);
    copy_array(array_buildings[*building_index].supplies, buildings[choice_index].supplies);
    array_buildings[*building_index].position = position;
    array_buildings[*building_index].player_index = player_ind;
    return &array_buildings[(*building_index)++];
}

building_t *get_building_adress(unsigned int building_index) {
    return &buildings[building_index];
}

