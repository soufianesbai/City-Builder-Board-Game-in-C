#include <stdio.h>
#include <stdlib.h>

#include "../src/player.h"
#include "../src/resource.h"
#include "../src/worker.h"
#include "../src/building.h"

int main()
{
    // Initialisation des ressources pour le joueur
    unsigned int initial_resources[NUM_RESOURCES] = {100, 100, 100, 100, 100, 100};

    // Créer un joueur
    struct player_t player = create_player("Soufiane", initial_resources);
    printf("Joueur créé : %s\n", player.name);

    // Afficher les ressources du joueur
    print_resources(&player);

    // Créer un employé
    struct worker_t worker1 = {"Employé1", 0, 0}; // Exemple d'employé
    int result = add_worker(&player, &worker1);
    if (result)
    {
        printf("Employé ajouté : %s\n", worker1.name);
    }
    else
    {
        printf("Echec de l'ajout de l'employé\n");
    }

    // Créer un bâtiment
    struct building_t building1 = {"Ferme", {50, 50, 50, 50, 50, 50}, {0, 0}}; // Exemple de bâtiment
    result = add_building(&player, &building1);
    if (result)
    {
        printf("Bâtiment ajouté : %s\n", building1.name);
    }
    else
    {
        printf("Echec de l'ajout du bâtiment\n");
    }

    // Vérifier si le joueur peut se permettre un bâtiment
    unsigned int cost[NUM_RESOURCES] = {30, 30, 30, 30, 30, 30}; // Exemple de coût
    if (can_afford(&player, cost))
    {
        printf("Le joueur peut acheter ce bâtiment\n");
    }
    else
    {
        printf("Le joueur ne peut pas acheter ce bâtiment\n");
    }

    // Acheter un bâtiment
    result = buy_building(&player, cost);
    if (result)
    {
        printf("Bâtiment acheté avec succès\n");
    }
    else
    {
        printf("Echec de l'achat du bâtiment\n");
    }

    // Afficher les ressources après l'achat
    print_resources(&player);

    // Construire un bâtiment
    struct position_t *position1 = make_position(1, 2);
    result = build_building(&building1, &player, position1);
    if (result)
    {
        printf("Bâtiment construit : %s\n", building1.name);
    }
    else
    {
        printf("Echec de la construction du bâtiment\n");
    }

    // Afficher les ressources après la construction
    print_resources(&player);

    return 0;
}
