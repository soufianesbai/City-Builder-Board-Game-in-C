#ifndef PLAYER_H
#define PLAYER_H

#include "resource.h"
#include "worker.h"
#include "building.h"

#define MAX_BUILDINGS_PER_PLAYER 7
#define MAX_WORKERS_PER_PLAYER 6

// Structure représentant un joueur
struct player_t {
    char* name;
    unsigned int resources[NUM_RESOURCES];
    struct worker_t* workers[MAX_WORKERS_PER_PLAYER];
    struct building_t* buildings[MAX_BUILDINGS_PER_PLAYER];
};

// Fonction pour créer un joueur
struct player_t* create_player(char* name, unsigned int resources[NUM_RESOURCES]);

// Fonction pour ajouter un bâtiment au joueur
int add_building(struct player_t* player,struct player_t * ,struct building_t* building);

// Fonction pour ajouter un travailleur au joueur
int add_worker(struct player_t* player, struct worker_t* worker);

// Fonction pour mettre à jour les ressources d'un joueur
void update_resources(struct player_t* player, unsigned int change[NUM_RESOURCES]);

// Fonction pour vérifier si le joueur a suffisamment de ressources pour une opération
int can_afford(struct player_t* player, unsigned int cost[NUM_RESOURCES]);

// Réalise l'achat en diminuant les ressources du joueur
int buy_building(struct player_t* player, unsigned int cost[NUM_RESOURCES]);

#endif // PLAYER_H
