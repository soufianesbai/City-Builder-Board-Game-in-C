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

    int used_colors[MAX_COLORS] = {0};

    for (int i = 0; i < player_count; i++)
    {
        // Attribuer une couleur aléatoire non utilisée
        enum color_t color;
        do
        {
            color = rand() % MAX_COLORS;
        } while (used_colors[color]);

        used_colors[color] = 1; // Marquer la couleur comme utilisée

        unsigned int initial_resources[NUM_RESOURCES] = {0, 0, 0, 0, 0, 0};
        char name[MAX_NAME_LENGTH];
        snprintf(name, MAX_NAME_LENGTH, "%s", color_to_string(color));
        players[i] = create_player(name, initial_resources);

        printf("%s%s%s\033[0m a été ajouté en tant que joueur %d.\n", color_start(color), color_to_string(color), color_stop(), i + 1);
    }

    printf("Le jeu commence avec %d joueurs.\n", player_count);

    return 0;
}