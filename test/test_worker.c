#include <stdio.h>
#include <stdlib.h>

#include "../src/worker.h"
#include "../src/position.h"
#include "../src/resource.h"

int main()
{
    // Initialiser quelques ressources pour tester
    unsigned int costs[NUM_RESOURCES] = {10, 20, 30, 0, 15, 10};

    // Créer une position initiale
    struct position_t *initial_position = make_position(2, 2);

    if (initial_position == NULL)
    {
        fprintf(stderr, "Erreur : impossible de créer la position initiale\n");
        return 1;
    }

    // Initialiser un travailleur
    struct worker_t worker1;
    initialize_worker(&worker1, "Soufiane", costs, initial_position);

    // Afficher les détails du travailleur
    printf("Nom du travailleur : %s\n", worker1.name);

    char pos_str[MAX_POS_STR];
    position_to_string(worker1.position, pos_str);
    printf("Position initiale : %s\n", pos_str);

    // Créer une nouvelle position
    struct position_t *new_position = make_position(3, 2);

    if (new_position == NULL)
    {
        fprintf(stderr, "Erreur : impossible de créer une nouvelle position\n");
        return 1;
    }

    // Modifier la position du travailleur
    assign_position(&worker1, new_position);

    // Afficher la nouvelle position
    position_to_string(worker1.position, pos_str);
    printf("Nouvelle position : %s\n", pos_str);

    return 0;
}
