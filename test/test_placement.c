#include <stdio.h>
#include <stdlib.h>

#include "../src/placement.h"
#include "../src/board.h"
#include "../src/worker.h"
#include "../src/position.h"
#include "../src/building.h"
#include "../src/position.h"

// Fonction pour afficher les résultats des tests
void print_board(struct game_board_t *board)
{
    printf("État du plateau de jeu :\n");
    for (int i = 0; i < MAX_X; i++)
    {
        for (int j = 0; j < MAX_Y; j++)
        {
            if (board->workers[i][j] != NULL)
            {
                printf("Worker: %s, Position: (%d, %d)\n", board->workers[i][j]->name, i, j);
            }
            if (board->buildings[i][j] != NULL)
            {
                printf("Building: %s, Position: (%d, %d)\n", board->buildings[i][j]->name, i, j);
            }
        }
    }
}

int main()
{
    // Définir quelques travailleurs pour les tests
    struct worker_t worker1 = {"Employé1"};
    struct worker_t worker2 = {"Employé2"};
    struct worker_t worker3 = {"Employé3"};
    struct worker_t worker4 = {"Employé4"};

    // Initialisation de quelques positions sur le plateau
    struct position_t *pos_1 = make_position(0, 0);
    struct position_t *pos_2 = make_position(1, 1);
    struct position_t *pos_3 = make_position(2, 2);
    struct position_t *pos_4 = make_position(3, 3);

    // Créer un plateau de jeu
    create_game_board(&board);

    // Définir un tableau de travailleurs pour les tests
    struct worker_t *workers[] = {&worker1, &worker2, &worker3, &worker4};
    unsigned int worker_count = 4;

    // Afficher un message de confirmation de création du plateau
    printf("Plateau de jeu créé avec succès.\n");

    // Placer les bâtiments sur certaines positions pour tester l'exclusion des zones occupées
    struct building_t building = {"Ferme", {10, 10, 10, 10, 10, 10}};
    place_building(&board, pos_1, &building);
    place_building(&board, pos_2, &building);

    // Appel de la fonction pour placer les employés de manière optimale
    place_employees_optimal(&board, workers, worker_count);

    // Affichage des résultats
    print_board(&board);

    return 0;
}
