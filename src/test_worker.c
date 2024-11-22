#include <stdio.h>
#include "worker.h"
#include "position.h"
#include "resource.h"

int main()
{
    // Définir quelques ressources de test
    unsigned int costs[NUM_RESOURCES] = {10, 20, 30, 0, 15, 10};

    // Créer une position initiale
    struct position_t initial_position = {2, 2};

    // Créer un employé
    struct worker_t worker1;
    init_worker(&worker1, "Soufiane", costs, &initial_position);

    // Afficher les détails de l'employé
    printf("Worker Name: %s\n", worker1.name);
    printf("Initial Position: (%u, %u)\n", worker1.position->x, worker1.position->y);
    printf("Maintenance Costs: ");
    for (int i = 0; i < NUM_RESOURCES; i++)
    {
        printf("%u ", worker1.maintenance_cost[i]);
    }
    printf("\n");

    // Modifier la position de l'employé
    struct position_t new_position = {3, 3};
    assign_position(&worker1, &new_position);

    // Vérifier la nouvelle position
    printf("New Position: (%u, %u)\n", worker1.position->x, worker1.position->y);

    // Accéder aux coûts d'entretien via la fonction
    unsigned int *retrieved_costs = get_worker_maintenance_cost(&worker1);
    printf("Retrieved Maintenance Costs: ");
    for (int i = 0; i < NUM_RESOURCES; i++)
    {
        printf("%u ", retrieved_costs[i]);
    }
    printf("\n");

    return 0;
}
