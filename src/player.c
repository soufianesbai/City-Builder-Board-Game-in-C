#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "player.h"
#include "resource.h"
#include "worker.h"
#include "building.h"

// Fonction pour créer un joueur (sans malloc)
struct player_t create_player(char *name, unsigned int resources[NUM_RESOURCES])
{
    struct player_t player; // Déclaration d'un joueur local sur la pile

    // Copier le nom dans la structure
    strncpy(player.name, name, MAX_NAME_LENGTH);
    player.name[MAX_NAME_LENGTH - 1] = '\0'; // S'assurer que le nom est nul-terminé

    // Initialiser les ressources
    for (int i = 0; i < NUM_RESOURCES; i++)
    {
        player.resources[i] = resources[i];
    }

    // Initialiser les travailleurs
    for (int i = 0; i < MAX_WORKERS_PER_PLAYER; i++)
    {
        player.workers[i] = (struct worker_t){0}; // Initialisation par défaut
    }

    // Initialiser les bâtiments
    for (int i = 0; i < MAX_BUILDINGS_PER_PLAYER; i++)
    {
        player.buildings[i] = (struct building_t){0}; // Initialisation par défaut
    }

    return player; // Retourner une copie de la structure
}

int add_building(struct player_t *player, struct building_t *building)
{
    for (int i = 0; i < MAX_BUILDINGS_PER_PLAYER; i++)
    {
        if (player->buildings[i].name[0] == '\0')
        {                                     // Vérifier si le bâtiment est vide (non initialisé)
            player->buildings[i] = *building; // Copier les données du bâtiment dans l'élément
            return 1;                         // Succès
        }
    }
    return 0; // Echec, pas d'espace pour un nouveau bâtiment
}

int add_worker(struct player_t *player, struct worker_t *worker)
{
    for (int i = 0; i < MAX_WORKERS_PER_PLAYER; i++)
    {
        if (player->workers[i].name[0] == '\0')
        {                                 // Vérifier si le travailleur est vide (non initialisé)
            player->workers[i] = *worker; // Copier les données du travailleur dans l'élément
            return 1;                     // Succès
        }
    }
    return 0; // Echec, pas d'espace pour un nouveau travailleur
}

// Fonction pour mettre à jour les ressources d'un joueur
void update_resources(struct player_t *player, unsigned int change[NUM_RESOURCES])
{
    unsigned int new_resources[NUM_RESOURCES];

    // Calculer les nouvelles ressources avec addition
    resource_add(player->resources, change, new_resources);

    // Vérifier si les nouvelles ressources sont valides (par exemple, pas de valeurs négatives)
    if (resource_le_than(new_resources, player->resources) == 0)
    {
        for (int i = 0; i < NUM_RESOURCES; i++)
        {
            player->resources[i] = new_resources[i];
        }
    }
}

// Vérifie si le joueur a suffisamment de ressources pour acheter un bâtiment
int can_afford(struct player_t *player, unsigned int cost[NUM_RESOURCES])
{
    return !resource_le_than(cost, player->resources); // Retourne 1 si les ressources sont suffisantes, sinon 0
}

// Réalise l'achat en diminuant les ressources du joueur
int buy_building(struct player_t *player, unsigned int cost[NUM_RESOURCES])
{
    if (can_afford(player, cost))
    {
        resource_sub(player->resources, cost, player->resources); // Diminue les ressources du joueur
        return 1;                                                 // Achat réussi
    }
    else
    {
        return 0; // Pas assez de ressources
    }
}

// Function to build a building if resources are sufficient
int build_building(struct building_t *building,
                   struct player_t *player,
                   struct position_t *position)
{
    // Check if the player has enough resources to build the building
    if (!can_afford(player, building->costs))
    {
        printf("Ressources insuffisantes pour construire '%s'.\n", building->name);
        return 0; // Construction failed
    }

    // Subtract the costs from the player's resources
    resource_sub(player->resources, building->costs, player->resources);

    // Assign the building's position
    building->position = position;

    printf("Le bâtiment '%s' a été construit à la position (%u, %u).\n",
           building->name, position_x(position), position_y(position));
    return 1; // Construction successful
}

// Fonction de test pour afficher les ressources du joueur
void print_resources(struct player_t *player)
{
    printf("Ressources du joueur %s : ", player->name);
    for (int i = 0; i < NUM_RESOURCES; i++)
    {
        printf("%u ", player->resources[i]);
    }
    printf("\n");
}
struct player_t get_random_player(struct player_t players[num_players]){
  int random_index = rand() % num_players;
  return players[random_index];
}
