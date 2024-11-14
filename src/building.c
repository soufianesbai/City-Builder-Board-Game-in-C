#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "building.h"
#include "player.h"
#include "resource.h"

// Fonction pour initialiser les bâtiments par défaut
void initialize_default_buildings(struct building_t *buildings)
{
  // Initialiser le tableau de batiments avec les valeurs par défaut
  unsigned int value_farm[] = WOOD(1);
  unsigned int earns_farm[] = GOLD(3);
  unsigned int costs_farm[] = GOLD(1);
  unsigned int supplies_farm[] = CORN(1);

  unsigned int value_sawmill[] = WOOD(2);
  unsigned int earns_sawmill[] = GOLD(4);
  unsigned int costs_sawmill[] = GOLD(1);
  unsigned int supplies_sawmill[] = WOOD(3);

  unsigned int value_pontoon[] = WOOD(3);
  unsigned int earns_pontoon[] = GOLD(5);
  unsigned int costs_pontoon[] = GOLD(1);
  unsigned int supplies_pontoon[] = FISH(2);

  unsigned int value_quarry[] = WOOD(3);
  unsigned int earns_quarry[] = GOLD(5);
  unsigned int costs_quarry[] = GOLD(2);
  unsigned int supplies_quarry[] = STONE(2);

  // Remplit le tableau de batiments
  struct building_t buildings_data[] = {
      {"Farm", value_farm, earns_farm, costs_farm, supplies_farm},
      {"Sawmill", value_sawmill, earns_sawmill, costs_sawmill, supplies_sawmill},
      {"Pontoon", value_pontoon, earns_pontoon, costs_pontoon, supplies_pontoon},
      {"Quarry", value_quarry, earns_quarry, costs_quarry, supplies_quarry},
      {0, 0}};

  // Copier les batiments par défaut dans le tableau de batiments du joueur
  for (int i = 0; i < MAX_BUILDINGS_PER_PLAYER; i++)
  {
    buildings[i] = buildings_data[i % 4];
  }
}

// Fonction d'initialisation d'un bâtiment
void initialize_building(struct building_t *building,
                         const char *name,
                         unsigned int value[NUM_RESOURCES],
                         unsigned int earns[NUM_RESOURCES],
                         unsigned int costs[NUM_RESOURCES],
                         unsigned int supplies[NUM_RESOURCES])
{
  strncpy(building->name, name, MAX_BUILDING_NAME);
  memcpy(building->value, value, sizeof(unsigned int) * NUM_RESOURCES);
  memcpy(building->earns, earns, sizeof(unsigned int) * NUM_RESOURCES);
  memcpy(building->costs, costs, sizeof(unsigned int) * NUM_RESOURCES);
  memcpy(building->supplies, supplies, sizeof(unsigned int) * NUM_RESOURCES);
}

// Fonction pour créer un batiment
void initialize_building(struct building_t *building,
                         char *name,
                         unsigned int value[NUM_RESOURCES],
                         unsigned int earns[NUM_RESOURCES],
                         unsigned int costs[NUM_RESOURCES],
                         unsigned int supplies[NUM_RESOURCES],
                         struct position_t position)
{
  strncpy(building->name, name, MAX_BUILDING_NAME - 1);
  building->name[MAX_BUILDING_NAME - 1] = '\0'; // S'assure que la chaîne est terminée

  // Copie les valeurs de ressources
  for (int i = 0; i < NUM_RESOURCES; i++)
  {
    building->value[i] = value[i];
    building->earns[i] = earns[i];
    building->costs[i] = costs[i];
    building->supplies[i] = supplies[i];
  }
  building->position = position;
}

// Fonction pour construire un bâtiment si les ressources sont suffisantes
int build_building(struct building_t *building,
                   struct player_t *player,
                   struct position_t *position)
{
  // Vérifie si le joueur a assez de ressources pour construire le bâtiment
  if (!player_can_afford(player, building->costs))
  {
    printf("Ressources insuffisantes pour construire '%s'.\n", building->name);
    return 0; // Échec de la construction
  }

  // Soustrait les coûts des ressources du joueur
  resource_sub(player->resources, building->costs, player->resources);

  // Assigne la position du bâtiment
  building->position = *position;

  printf("Le bâtiment '%s' a été construit à la position (%u, %u).\n",
         building->name, position->x, position->y);
  return 1; // Construction réussie
}

// Fonction pour afficher les informations d'un bâtiment
void print_building_info(const struct building_t *building)
{
  printf("Nom du bâtiment: %s\n", building->name);
  printf("Coûts de construction:\n");
  for (int i = 0; i < NUM_RESOURCES; i++)
  {
    printf("  %s: %u\n", resource_to_string(i), building->costs[i]);
  }
  printf("Ressources générées par le bâtiment:\n");
  for (int i = 0; i < NUM_RESOURCES; i++)
  {
    printf("  %s: %u\n", resource_to_string(i), building->earns[i]);
  }
  printf("Position: (%u, %u)\n", building->position.x, building->position.y);
}