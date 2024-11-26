#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "building.h"
#include "resource.h"
#include "player.h"
#include "position.h"

int main()
{
    // Initialisation du tableau de batiments
    struct building_t buildings[MAX_BUILDINGS_PER_PLAYER];

    // Initialisation les batiments avec des positions valides
    struct position_t *positions[MAX_POSITIONS] = {NULL};
    positions[0] = make_position(0, 0);
    positions[1] = make_position(1, 0);
    positions[2] = make_position(2, 3);
    positions[3] = make_position(2, 1);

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
    struct position_t *custom_position = make_position(3, 3);

    // Initialiser un batiment personnalisé
    initialize_building(&custom_building, "Custom building", value, earns, costs, supplies, &custom_position);

    // Afficher les informations du batiment personnalisé
    printf("\nInformations sur le batiment personnalisé:\n");
    print_building_info(&custom_building);

    return 0;
}
