#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "color.h"
#include "position.h"
#include "worker.h"
#include "building.h"
#include "board.h"
#include "resource.h"
#include "player.h"
#include "placement.h"

// Prototype de la fonction qui gère les actions des joueurs (à implémenter plus tard)
int player_action(struct player_t *player, struct game_board_t *board);

int main(void)
{
    struct game_board_t board;
    create_game_board(&board);

    unsigned int player_count = 2;
    struct player_t players[MAX_PLAYERS];

    for (int i = 0; i < player_count; i++)
    {
        char name[MAX_NAME_LENGTH];
        printf("Entrez le nom du joueur %d : ", i + 1);
        scanf("%s", name);

        unsigned int initial_resources[NUM_RESOURCES] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
        players[i] = create_player(name, initial_resources);
    }

    printf("Le jeu commence avec %d joueurs.\n", player_count);

    return 0;
}