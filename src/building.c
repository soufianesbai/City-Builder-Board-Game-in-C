#include <stdio.h>
#include <string.h>

#include "building.h"
#include "player.h"
#include "resource.h"

// Function to get corn resources
void get_corn(unsigned int x, unsigned int *corn)
{
  corn[0] = 0;
  corn[1] = x;
  corn[2] = 0;
  corn[3] = 0;
  corn[4] = 0;
  corn[5] = 0;
}

// Function to get fish resources
void get_fish(unsigned int x, unsigned int *fish)
{
  fish[0] = 0;
  fish[1] = 0;
  fish[2] = x;
  fish[3] = 0;
  fish[4] = 0;
  fish[5] = 0;
}

// Function to get wood resources
void get_wood(unsigned int x, unsigned int *wood)
{
  wood[0] = 0;
  wood[1] = 0;
  wood[2] = 0;
  wood[3] = x;
  wood[4] = 0;
  wood[5] = 0;
}

// Function to get stone resources
void get_stone(unsigned int x, unsigned int *stone)
{
  stone[0] = 0;
  stone[1] = 0;
  stone[2] = 0;
  stone[3] = 0;
  stone[4] = x;
  stone[5] = 0;
}

// Function to get gold resources
void get_gold(unsigned int x, unsigned int *gold)
{
  gold[0] = 0;
  gold[1] = 0;
  gold[2] = 0;
  gold[3] = 0;
  gold[4] = 0;
  gold[5] = x;
}

// Function to initialize default buildings
void initialize_default_buildings(struct building_t *buildings, struct position_t *positions)
{
  // Static arrays for resource values
  unsigned int value_farm[NUM_RESOURCES], earns_farm[NUM_RESOURCES], costs_farm[NUM_RESOURCES], supplies_farm[NUM_RESOURCES];
  unsigned int value_sawmill[NUM_RESOURCES], earns_sawmill[NUM_RESOURCES], costs_sawmill[NUM_RESOURCES], supplies_sawmill[NUM_RESOURCES];
  unsigned int value_pontoon[NUM_RESOURCES], earns_pontoon[NUM_RESOURCES], costs_pontoon[NUM_RESOURCES], supplies_pontoon[NUM_RESOURCES];
  unsigned int value_quarry[NUM_RESOURCES], earns_quarry[NUM_RESOURCES], costs_quarry[NUM_RESOURCES], supplies_quarry[NUM_RESOURCES];

  // Initialize the arrays with default values
  get_wood(1, value_farm);
  get_gold(3, earns_farm);
  get_gold(1, costs_farm);
  get_corn(1, supplies_farm);

  get_wood(2, value_sawmill);
  get_gold(4, earns_sawmill);
  get_gold(1, costs_sawmill);
  get_wood(3, supplies_sawmill);

  get_wood(3, value_pontoon);
  get_gold(5, earns_pontoon);
  get_gold(1, costs_pontoon);
  get_fish(2, supplies_pontoon);

  get_wood(3, value_quarry);
  get_gold(5, earns_quarry);
  get_gold(2, costs_quarry);
  get_stone(2, supplies_quarry);

  // Fill the buildings array
  for (int i = 0; i < MAX_BUILDINGS_PER_PLAYER; i++)
  {
    struct position_t position = positions[i]; // Specific position for each building

    switch (i % 4)
    {
    case 0:
      initialize_building(&buildings[i], "Farm", value_farm, earns_farm, costs_farm, supplies_farm, position);
      break;
    case 1:
      initialize_building(&buildings[i], "Sawmill", value_sawmill, earns_sawmill, costs_sawmill, supplies_sawmill, position);
      break;
    case 2:
      initialize_building(&buildings[i], "Pontoon", value_pontoon, earns_pontoon, costs_pontoon, supplies_pontoon, position);
      break;
    case 3:
      initialize_building(&buildings[i], "Quarry", value_quarry, earns_quarry, costs_quarry, supplies_quarry, position);
      break;
    default:
      break;
    }
  }
}

// Function to initialize a building
void initialize_building(struct building_t *building,
                         const char *name,
                         unsigned int value[NUM_RESOURCES],
                         unsigned int earns[NUM_RESOURCES],
                         unsigned int costs[NUM_RESOURCES],
                         unsigned int supplies[NUM_RESOURCES],
                         struct position_t position)

{
  strncpy(building->name, name, MAX_BUILDING_NAME);
  building->name[MAX_BUILDING_NAME - 1] = '\0'; // Ensure null termination
  memcpy(building->value, value, sizeof(unsigned int) * NUM_RESOURCES);
  memcpy(building->earns, earns, sizeof(unsigned int) * NUM_RESOURCES);
  memcpy(building->costs, costs, sizeof(unsigned int) * NUM_RESOURCES);
  memcpy(building->supplies, supplies, sizeof(unsigned int) * NUM_RESOURCES);
  building->position = position; // Set the position of the building
}

// Function to build a building if resources are sufficient
int build_building(struct building_t *building,
                   struct player_t *player,
                   struct position_t *position)
{
  // Check if the player has enough resources to build the building
  if (!can_afford(player, building->costs))
  {
    printf("Ressources insuffisantes pour construire '%s'.\n", building->name);
    return 0; // Construction failed
  }

  // Subtract the costs from the player's resources
  resource_sub(player->resources, building->costs, player->resources);

  // Assign the building's position
  building->position = *position;

  printf("Le bâtiment '%s' a été construit à la position (%u, %u).\n",
         building->name, position->x, position->y);
  return 1; // Construction successful
}

// Function to print building information
void print_building_info(const struct building_t *building)
{
  printf("Nom du bâtiment: %s\n", building->name);

  printf("Valeur d'achat:\n");
  for (int i = 1; i < NUM_RESOURCES; i++)
  {
    printf("  %s: %u\n", resource_to_string(i), building->value[i]);
  }

  printf("Ressources générées par le bâtiment:\n");
  for (int i = 1; i < NUM_RESOURCES; i++)
  {
    printf("  %s: %u\n", resource_to_string(i), building->earns[i]);
  }

  printf("Coûts de construction:\n");
  for (int i = 1; i < NUM_RESOURCES; i++)
  {
    printf("  %s: %u\n", resource_to_string(i), building->costs[i]);
  }

  printf("Production du bâtiment:\n");
  for (int i = 1; i < NUM_RESOURCES; i++)
  {
    printf("  %s: %u\n", resource_to_string(i), building->supplies[i]);
  }
  printf("Position: (%u, %u)\n", building->position.x, building->position.y);
}