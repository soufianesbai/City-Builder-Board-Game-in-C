#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>
#include "resource.h"
#include "position.h"
#include"board.h"
#include<string.h>
#define NUM_ROUNDS 3

struct game_board_t board ;
void recuperer_ressources(struct game_board_t *board, const struct position_t *pos, struct player_t *player) {
  struct cell_t *cell = &board->grid[position_x(pos)][position_y(pos)];
    if (cell->type == MINE) {
        int *mine_resources = (int *)cell->data; // Ressources dans la mine
        unsigned int converted_resources[NUM_RESOURCES];
        
        // Conversion des ressources en unsigned int
        for (int i = 0; i < NUM_RESOURCES; i++) {
            converted_resources[i] = (unsigned int)mine_resources[i];
        }
        
        resource_add(player->resources, converted_resources, player->resources);
        printf("%s a récupéré des ressources depuis une mine à (%d, %d).\n", player->name, position_x(pos), position_y(pos));
    } else {
      printf("Pas de mine à (%d, %d).\n", position_x(pos), position_y(pos));
    }
}


void activate_building(struct building_t *building, struct player_t *player) {
    if (can_afford(player, building->costs)) {
        // Déduction des ressources
        for (int i = 0; i < NUM_RESOURCES; i++) {
            player->resources[i] -= building->costs[i];
        }
        // Ajout des ressources fournies par le bâtiment
        for (int i = 0; i < NUM_RESOURCES; i++) {
            player->resources[i] += building->supplies[i];
        }
        printf("%s a activé le bâtiment %s.\n", player->name, building->name);
    } else {
        printf("%s n'a pas assez de ressources pour activer le bâtiment %s.\n", player->name, building->name);
    }
}

void play_turn(struct player_t *player, struct game_board_t *board) {
    printf("Tour de %s :\n", player->name);

    // Exemple d'interaction : récupération de ressources
    struct position_t* pos = make_position(2, 3); // Exemple de position
    recuperer_ressources(board, pos, player);

    // Exemple d'interaction : activation d'un bâtiment
    if (player->buildings[0].name[0] != '\0') { // Si le joueur a un bâtiment
        activate_building(&player->buildings[0], player);
    }

    print_resources(player);
}

void play_round(struct player_t *players, int num_players, struct game_board_t *board) {
    for (int i = 0; i < num_players; i++) {
        play_turn(&players[i], board);
    }
}

int main(int argc, char *argv[]) {
    int num_players = argc - 1;
    if (num_players < 1 || num_players > MAX_PLAYERS) {
        printf("Nombre de joueurs invalide. Veuillez entrer entre 1 et %d joueurs.\n", MAX_PLAYERS);
        return 1;
    }

    struct game_board_t board;
    create_game_board(&board);

    struct player_t players[MAX_PLAYERS];
    for (int i = 0; i < num_players; i++) {
        strcpy(players[i].name, argv[i + 1]);
        for (int j = 0; j < NUM_RESOURCES; j++) {
            players[i].resources[j] = 0;
        }
    }

    printf("Début du jeu avec %d joueurs.\n", num_players);
    for (int round = 0; round < NUM_ROUNDS; round++) {
        printf("=== Manche %d ===\n", round + 1);
        play_round(players, num_players, &board);
    }

    printf("Fin du jeu. Résultats finaux :\n");
    for (int i = 0; i < num_players; i++) {
        print_resources(&players[i]);
    }

    return 0;
}
