#include <stdio.h>

#include "../src/board.h"
#include "../src/position.h"
#include "../src/worker.h"
#include "../src/building.h"
#include "../src/player.h"

int main()
{
    // Définir des positions de test
    struct position_t *test_pos_1 = make_position(3, 2);
    struct position_t *test_pos_2 = make_position(2, 2);
    struct position_t *test_pos_3 = make_position(1, 2);

    // Définir des bâtiments et employés de test
    struct building_t test_building = {"Ferme", {10, 10, 10, 10, 10, 10}};
    struct worker_t test_worker = {"Employé1"};
    // Créer un plateau de jeu
    create_game_board(&board);

    // Afficher un message de confirmation de création du plateau
    printf("Plateau de jeu créé avec succès.\n");

    // Test de placement de bâtiment
    if (place_building(&board, test_pos_1, &test_building))
    {
        printf("Bâtiment 'Ferme' placé à la position (%d, %d).\n", position_x(test_pos_1), position_y(test_pos_1));
    }
    else
    {
        printf("Échec du placement du bâtiment à la position (%d, %d).\n", position_x(test_pos_1), position_y(test_pos_1));
    }

    // Tester une position déjà occupée
    if (!place_building(&board, test_pos_1, &test_building))
    {
        printf("Échec du placement du bâtiment à la position (%d, %d) : déjà occupée.\n", position_x(test_pos_1), position_y(test_pos_1));
    }

    // Test de placement d'un employé
    if (place_worker(&board, test_pos_2, &test_worker))
    {
        printf("Employé 'Employé1' placé à la position (%d, %d).\n", position_x(test_pos_2), position_y(test_pos_2));
    }
    else
    {
        printf("Échec du placement du employé à la position (%d, %d).\n", position_x(test_pos_2), position_y(test_pos_2));
    }

    // Tester une position déjà occupée par un employé
    if (!place_worker(&board, test_pos_2, &test_worker))
    {
        printf("Échec du placement du employé à la position (%d, %d) : déjà occupée.\n", position_x(test_pos_2), position_y(test_pos_2));
    }

    // Tester la récupération d'un employé
    struct worker_t *retrieved_worker = get_worker_at(&board, test_pos_2);
    if (retrieved_worker != NULL)
    {
        printf("Employé récupéré à la position (%d, %d) : %s\n", position_x(test_pos_2), position_y(test_pos_2), retrieved_worker->name);
    }
    else
    {
        printf("Aucun employé trouvé à la position (%d, %d).\n", position_x(test_pos_2), position_y(test_pos_2));
    }

    // Tester la récupération d'un employé inexistant
    retrieved_worker = get_worker_at(&board, test_pos_3);
    if (retrieved_worker == NULL)
    {
        printf("Aucun employé trouvé à la position (%d, %d).\n", position_x(test_pos_3), position_y(test_pos_3));
    }

    return 0;
}
