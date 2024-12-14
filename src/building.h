#ifndef BUILDING_H
#define BUILDING_H

#include "color.h"
#include "position.h"
#include "resource.h"

#define MAX_BUILDING_NAME 50
#define MAX_BUILDINGS_PER_PLAYER 7

typedef struct
{
    char name[MAX_BUILDING_NAME];         
    unsigned int value[NUM_RESOURCES];    
    unsigned int earns[NUM_RESOURCES];    
    unsigned int costs[NUM_RESOURCES];    
    unsigned int supplies[NUM_RESOURCES]; 
    struct position_t *position;          
} building_t;

#endif // BUILDING_H