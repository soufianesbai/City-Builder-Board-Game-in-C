#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "building.h"
#include "player.h"
#include "resource.h>

// Fonction pour créer un batiment
void initialize_building(struct building_t* building, 
                         const char* name, 
                         unsigned int value[NUM_RESOURCES], 
                         unsigned int earns[NUM_RESOURCES], 
                         unsigned int costs[NUM_RESOURCES], 
                         unsigned int supplies[NUM_RESOURCES],
			 struct position_t position) {
  strncpy(building->name, name, MAX_BUILDING_NAME - 1);
  building->name[MAX_BUILDING_NAME - 1] = '\0';

  for (int i = 0; i < NUM_RESOURCES; i++) {
    building->value[i] = value[i];
    building->earns[i] = earns[i];
    building->costs[i] = costs[i];
    building->supplies[i] = supplies[i];
  }
  building->position = position;
}

// Fonction pour construire un bâtiment si les ressources sont suffisantes
int build_building(struct building_t* building, 
                   struct player_t* player, 
                   struct position_t* position) {
  if (player_had_enough_ressources(player, buillding->costs)) {
    unsigned int new_resources[NUM_RESOURCES];
    resource_sub(player->resources, building->costs, new_resources);
    
    for (int i = 0; i < NEW_RESOURCES; i++) {
      player->resources[i] = new_resources[i];
    }


    for (int i = 0; i < MAX_BUILDINGS_PER_PLAYER; i++) {


// Fonction pour afficher les informations d'un bâtiment
void print_building_info(const struct building_t* building) {
    printf("Nom du bâtiment: %s\n", building->name);
    printf("Coûts de construction:\n");
    for (int i = 0; i < NUM_RESOURCES; i++) {
        printf("  %s: %u\n", resource_to_string(i), building->costs[i]);
    }
    printf("Ressources générées par le bâtiment:\n");
    for (int i = 0; i < NUM_RESOURCES; i++) {
        printf("  %s: %u\n", resource_to_string(i), building->earns[i]);
    }
    printf("Position: (%u, %u)\n", building->position.x, building->position.y);
}


    
