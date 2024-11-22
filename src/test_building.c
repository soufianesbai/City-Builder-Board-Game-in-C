#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "building.h"
#include "position.h"
#include "resource.h"
#include "player.h"

int main()
{
    // Initialisation des positions pour les tests
    struct position_t positions[MAX_POSITIONS] = {
        {0, 0}, {1, 0}, {2, 3}, {2, 1}};

    // Initialisation du tableau de batiments
    struct building_t buildings[MAX_BUILDINGS_PER_PLAYER];

    // Initialiser les batiments avec des valeurs par defaut
    initialize_default_buildings(buildings, positions);

    // Afficher les informations des batiments
    printf("Informations sur les batiments initialisés:\n");
    for (int i = 0; i <= 3; i++)
    {
        printf("\nBatiment %d:\n", i + 1);
        print_building_info(&buildings[i]);
    }

    // Créer un batiment personnalisé
    struct building_t custom_building;
    unsigned int value[NUM_RESOURCES] = {1, 2, 3, 4, 5, 6};
    unsigned int earns[NUM_RESOURCES] = {2, 3, 4, 5, 6, 1};
    unsigned int costs[NUM_RESOURCES] = {3, 4, 5, 6, 1, 2};
    unsigned int supplies[NUM_RESOURCES] = {4, 5, 6, 1, 2, 3};
    struct position_t custom_position = {3, 3};

    // Initialiser un batiment personnalisé
    initialize_building(&custom_building, "Custom building", value, earns, costs, supplies, custom_position);

    // Afficher les informations du batiment personnalisé
    printf("\nInformations sur le batiment personnalisé:\n");
    print_building_info(&custom_building);

    // Créer un joueur fictif (test avec un joueur)
    struct player_t player;
    // Initialisation fictive des resources du joueur
    unsigned int resources[NUM_RESOURCES] = {100, 100, 100, 100, 100, 100};
    memcpy(player.resources, resources, sizeof(resources));

    // Tester la construction d'un batiment
    if (build_building(&custom_building, &player, &custom_position))
    {
        printf("Le batiment a été construit avec succès!\n");
    }
    else
    {
        printf("La construction a échoué.\n");
    }

    return 0;
}
