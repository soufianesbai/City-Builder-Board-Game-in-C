#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "resource.h"
#include "worker.h"
#include "position.h"
#include "building.h"
#include "board.h"

// Fonction main pour tester les fonctions
int main()
{
    // Définir des travailleurs pour les tests
    struct worker_t worker1 = {"Worker 1"};
    struct worker_t worker2 = {"Worker 2"};
    struct worker_t worker3 = {"Worker 3"};
    struct worker_t *workers[] = {&worker1, &worker2, &worker3};
    unsigned int worker_count = 3;

    // Créer un plateau de jeu
    struct game_board_t board;
    create_game_board(&board);

    // Définir des positions de test
    struct position_t *test_pos_1 = make_position(2, 3);
    struct position_t *test_pos_2 = make_position(4, 5);

    // Placer quelques bâtiments sur le plateau pour éviter qu'ils ne soient sélectionnés
    struct building_t test_building = {"Ferme", {10, 10, 10, 10, 10, 10}};
    place_building(&board, test_pos_1, &test_building);

    // Afficher un message de confirmation de création du plateau
    printf("Plateau de jeu créé avec succès.\n");

    // Tester le calcul du total des ressources à une position donnée
    unsigned int total_res = total_resources(test_pos_1);
    printf("Total des ressources à la position (%d, %d): %u\n", position_x(test_pos_1), position_y(test_pos_1), total_res);

    // Tester la fonction place_employees_optimal pour trouver et placer les employés aux meilleures positions
    place_employees_optimal(&board, workers, worker_count);

    // Afficher un message de confirmation de placement des employés
    printf("Employés placés sur le plateau selon les positions optimales.\n");

    return 0;
}
