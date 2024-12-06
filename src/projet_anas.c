#include "board.h"
#include "color.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROUNDS 3

struct game_board_t board;

// Fonction pour obtenir la couleur d'un joueur de manière cyclique
enum color_t get_player_color(int player_index)
{
    return (enum color_t)(player_index % MAX_COLORS); // Cyclique
}

// Définition de la fonction dans le fichier source (par exemple board.c)
void initialize_resources(struct game_board_t *board)
{
    for (int x = 0; x < MAX_X; x++)
    {
        for (int y = 0; y < MAX_Y; y++)
        {
            struct cell_t *cell = &board->grid[x][y];
            // Initialisation des ressources pour chaque case de manière appropriée
            // Par exemple, si la case est une mine, on peut y placer des ressources
            if (cell->type == MINE)
            {
                int mine_resources[NUM_RESOURCES] = {10, 5, 0, 0, 0}; // Exemple de ressources
                cell->data = (void *)mine_resources;
            }
            else
            {
                cell->data = NULL; // Aucun travailleur ou mine, on peut le mettre à NULL
            }
        }
    }
}

// Fonction pour récupérer des ressources d'une mine
void recuperer_ressources(struct game_board_t *board, const struct position_t *pos, struct player_t *player)
{
    struct cell_t *cell = &board->grid[position_x(pos)][position_y(pos)];
    if (cell->type == MINE)
    {
        int *mine_resources = (int *)cell->data; // Ressources dans la mine
        unsigned int converted_resources[NUM_RESOURCES];

        // Conversion des ressources en unsigned int
        for (int i = 0; i < NUM_RESOURCES; i++)
        {
            converted_resources[i] = (unsigned int)mine_resources[i];
        }

        resource_add(player->resources, converted_resources, player->resources);
        printf("%s a récupéré des ressources depuis une mine à (%d, %d).\n", player->name, position_x(pos), position_y(pos));
    }
    else
    {
        printf("Pas de mine à (%d, %d).\n", position_x(pos), position_y(pos));
    }
}
void place_random_mines(struct game_board_t *board, int num_mines)
{
    for (int i = 0; i < num_mines; i++)
    {
        struct position_t *pos = make_position(rand() % MAX_X, rand() % MAX_Y);
        struct mine_t mine = {'w', {10, 5, 0, 0, 0}, pos}; // Exemple de mine avec ressources
        place_mine(board, pos, &mine);
    }
}

// Affichage du plateau avec les couleurs des joueurs
void display_board(struct game_board_t *board, struct player_t *players, int num_players)
{
    for (int y = 0; y < MAX_Y; y++)
    {
        for (int x = 0; x < MAX_X; x++)
        {
            struct cell_t *cell = &board->grid[x][y];
            if (cell->type == WORKER)
            {
                struct worker_t *worker = (struct worker_t *)cell->data;
                for (int i = 0; i < num_players; i++)
                {
                    // Associe la couleur au joueur possédant l'ouvrier
                    if (&players[i].workers[0] <= worker && worker < &players[i].workers[MAX_WORKERS_PER_PLAYER])
                    {
                        printf("%sW%s ", color_start(get_player_color(i)), color_stop());
                        break;
                    }
                }
            }
            else if (cell->type == BUILDING)
            {
                printf("%sB%s ", color_start(SHINY), color_stop());
            }
            else if (cell->type == MINE)
            {
                printf("%sM%s ", color_start(BROWN), color_stop());
            }
            else
            {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

// Fonction pour activer un bâtiment
void activate_building(struct building_t *building, struct player_t *player)
{
    if (can_afford(player, building->costs))
    {
        // Déduction des ressources
        for (int i = 0; i < NUM_RESOURCES; i++)
        {
            player->resources[i] -= building->costs[i];
        }
        // Ajout des ressources fournies par le bâtiment
        for (int i = 0; i < NUM_RESOURCES; i++)
        {
            player->resources[i] += building->supplies[i];
        }
        printf("%s a activé le bâtiment %s.\n", player->name, building->name);
    }
    else
    {
        printf("%s n'a pas assez de ressources pour activer le bâtiment %s.\n", player->name, building->name);
    }
}

// Fonction pour simuler un tour de jeu pour un joueur
void play_turn(struct player_t *player, struct game_board_t *board)
{
    printf("Tour de %s :\n", player->name);

    // Exemple d'interaction : récupération de ressources
    struct position_t *pos = make_position(2, 3); // Exemple de position
    recuperer_ressources(board, pos, player);

    // Exemple d'interaction : activation d'un bâtiment
    if (player->buildings[0].name[0] != '\0')
    { // Si le joueur a un bâtiment
        activate_building(&player->buildings[0], player);
    }

    print_resources(player);
}

// Fonction pour gérer les tours de jeu
void play_round(struct player_t *players, int num_players, struct game_board_t *board)
{
    for (int i = 0; i < num_players; i++)
    {
        play_turn(&players[i], board);
    }
}

// Fonction pour initialiser les mines et les travailleurs de manière aléatoire
void place_random_mines(struct game_board_t *board, int num_mines)
{
    for (int i = 0; i < num_mines; i++)
    {
        struct position_t *pos = make_position(rand() % MAX_X, rand() % MAX_Y);
        struct mine_t mine = {'w', {10, 5, 0, 0, 0}, pos}; // Exemple de mine avec ressources
        place_mine(board, pos, &mine);
    }
}

void place_random_workers(struct game_board_t *board, struct player_t *player, int num_workers)
{
    for (int i = 0; i < num_workers; i++)
    {
        struct position_t *pos = make_position(rand() % MAX_X, rand() % MAX_Y);
        struct worker_t worker = {0}; // Exemple de travailleur, initialisé à 0
        place_worker(board, pos, &worker);
        // On suppose qu'on a déjà une fonction pour affecter un travailleur au joueur
        player->workers[i] = worker;
    }
}

// Fonction principale
int main(int argc, char *argv[])
{
    int num_players = argc - 1;
    if (num_players < 1 || num_players > MAX_PLAYERS)
    {
        printf("Nombre de joueurs invalide. Veuillez entrer entre 1 et %d joueurs.\n", MAX_PLAYERS);
        return 1;
    }

    struct player_t players[MAX_PLAYERS];
    struct game_board_t board;

    srand(time(NULL)); // Initialiser le générateur de nombres aléatoires

    // Initialisation des joueurs
    for (int i = 0; i < num_players; i++)
    {
        strcpy(players[i].name, argv[i + 1]);
        for (int j = 0; j < NUM_RESOURCES; j++)
        {
            players[i].resources[j] = 0;
        }
    }

    // Créer le plateau de jeu
    create_game_board(&board);
    initialize_resources(&board);

    // Initialiser les mines et les travailleurs
    place_random_mines(&board, 5); // Exemple : placer 5 mines sur le plateau
    for (int i = 0; i < num_players; i++)
    {
        place_random_workers(&board, &players[i], 3); // Exemple : placer 3 travailleurs par joueur
    }

    printf("Début du jeu avec %d joueurs.\n", num_players);
    for (int round = 0; round < NUM_ROUNDS; round++)
    {
        printf("=== Manche %d ===\n", round + 1);
        play_round(players, num_players, &board);
        display_board(&board, players, num_players);
    }

    printf("Fin du jeu. Résultats finaux :\n");
    for (int i = 0; i < num_players; i++)
    {
        print_resources(&players[i]);
    }

    return 0;
}
