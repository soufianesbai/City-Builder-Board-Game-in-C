#ifndef PLAYER_H
#define PLAYER_H

#include "resource.h"
#include "worker.h"
#include "building.h"

#define MAX_BUILDINGS_PER_PLAYER 7
#define MAX_WORKERS_PER_PLAYER 6
#define MAX_NAME_LENGTH 50
#define MAX_PLAYERS 4

// Structure représentant un joueur
struct player_t
{
  char name[MAX_NAME_LENGTH];                            // Pointeur vers le nom du joueur
  unsigned int resources[NUM_RESOURCES];                 // Tableau de ressources
  struct worker_t workers[MAX_WORKERS_PER_PLAYER];       // Tableau d'employés placés sur la plateau
  struct building_t buildings[MAX_BUILDINGS_PER_PLAYER]; // Tableau de bâtiments
  unsigned int num_placed_workers;                       // Nombre d'employé
};

// Fonction pour créer un joueur
struct player_t create_player(char *name);

// Fonction pour ajouter un bâtiment au joueur
int add_building(struct player_t *player, struct building_t *building);

// Fonction pour construire un bâtiment si les ressources sont suffisantes
int build_building(struct building_t *building,
                   struct player_t *player,
                   struct position_t *position);

// Fonction pour ajouter un travailleur au joueur
int add_worker(struct player_t *player, struct worker_t *worker);

// Fonction pour mettre à jour les ressources d'un joueur
void update_resources(struct player_t *player, unsigned int change[NUM_RESOURCES]);

// Fonction pour vérifier si le joueur a suffisamment de ressources pour une opération
int can_afford(struct player_t *player, unsigned int cost[NUM_RESOURCES]); // Ensure this matches your implementation

// Réalise l'achat en diminuant les ressources du joueur
int buy_building(struct player_t *player, unsigned int cost[NUM_RESOURCES]);

// Function to build a building if resources are sufficient
int build_building(struct building_t *building,
                   struct player_t *player,
                   struct position_t *position);

// Fonction de test pour afficher les ressources du joueur
void print_resources(struct player_t *player);
struct player_t get_random_player(struct player_t players[MAX_PLAYERS]);

#endif // PLAYER_H
