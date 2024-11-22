#ifndef BUILDING_H
#define BUILDING_H

#include "resource.h"
#include "position.h"

struct position_t
{
    unsigned int x;
    unsigned int y;
};

struct player_t;

#define MAX_BUILDING_NAME 50
#define MAX_BUILDINGS_PER_PLAYER 7

void get_wood(unsigned int x, unsigned int *wood);
void get_gold(unsigned int x, unsigned int *gold);
void get_corn(unsigned int x, unsigned int *corn);
void get_fish(unsigned int x, unsigned int *fish);
void get_stone(unsigned int x, unsigned int *stone);

struct building_t
{
    char name[MAX_BUILDING_NAME];         // Nom du bâtiment (tableau de taille fixe)
    unsigned int value[NUM_RESOURCES];    // Valeur en ressources pour construire
    unsigned int earns[NUM_RESOURCES];    // Ressources générées par le bâtiment
    unsigned int costs[NUM_RESOURCES];    // Coûts de construction en ressources
    unsigned int supplies[NUM_RESOURCES]; // Quantité de ressources dans le bâtiment
    struct position_t position;           // Position du bâtiment
};

// Fonction pour initialiser les bâtiments par défaut
void initialize_default_buildings(struct building_t *buildings, struct position_t *positions);

// Fonction d'initialisation d'un bâtiment
void initialize_building(struct building_t *building,
                         const char *name,
                         unsigned int value[NUM_RESOURCES],
                         unsigned int earns[NUM_RESOURCES],
                         unsigned int costs[NUM_RESOURCES],
                         unsigned int supplies[NUM_RESOURCES],
                         struct position_t position);

// Fonction pour afficher les informations d'un bâtiment
void print_building_info(const struct building_t *building);

#endif // BUILDING_H
