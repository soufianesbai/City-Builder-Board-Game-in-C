#ifndef WORKER_H
#define WORKER_H

#include "resource.h"
#include "position.h"
#include "struct_position.h"

#define MAX_WORKERS_PER_PLAYER 6
#define MAX_NAME_LENGTH 50

// Définition de la structure pour un employé
struct worker_t
{
    char name[MAX_NAME_LENGTH];                   // Nom de l'employé
    unsigned int maintenance_cost[NUM_RESOURCES]; // Coût d'entretien (tableau des ressources)
    struct position_t position;                   // Position de l'employé
};

// Fonction pour initialiser un employé avec un nom et des coûts d'entretien
void init_worker(struct worker_t *worker, char *name, unsigned int maintenance_cost[NUM_RESOURCES], struct position_t position);

// Fonction pour assigner une position à un employé
void assign_position(struct worker_t *worker, struct position_t position);

// Fonction pour obtenir le coût d'entretien d'un employé
unsigned int *get_worker_maintenance_cost(struct worker_t *worker);

#endif // WORKER_H
