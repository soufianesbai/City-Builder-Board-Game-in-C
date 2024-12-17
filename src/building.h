#ifndef BUILDING_H
#define BUILDING_H

#include "color.h"
#include "position.h"
#include "resource.h"

#define MAX_BUILDING_NAME 50
#define MAX_BUILDINGS_PER_PLAYER 7
#define MAX_PLAYERS 4

typedef struct
{
    char name[MAX_BUILDING_NAME];         
    unsigned int value[NUM_RESOURCES];    
    unsigned int earns[NUM_RESOURCES];    
    unsigned int costs[NUM_RESOURCES];    
    unsigned int supplies[NUM_RESOURCES]; 
    struct position_t *position;
    unsigned int player_index;          
} building_t;

void copy_array(unsigned int destination[NUM_RESOURCES], unsigned int source[NUM_RESOURCES]);
building_t *init_building(building_t array_buildings[MAX_BUILDINGS_PER_PLAYER * MAX_PLAYERS], struct position_t *position, unsigned int player_ind, unsigned int choice_index, unsigned int *building_index);
building_t *get_building_adress(unsigned int building_index);


#endif 