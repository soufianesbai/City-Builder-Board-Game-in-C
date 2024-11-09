#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "position.h"
#include "resource.h"


#define MAX_WORKERS_PER_PLAYER 6

struct worker_t {
  char *name;
  unsigned int maintenance_cost[NUM_RESOURCES]
  struct position_t* position;
};

// Fonction pour créer un nouvel eployé avec un nom et des coûts
struct worker_t* create_worker(char* name, unsigned int maintenance_cost[NUM_RESOURCES], struct position_t* position) {
  struct worker_t* worker = malloc(sizeof(struct worker_t));
  worker->name = name;
  for (int i = 0; i < NUM_RESOURCES; i++) {
    worker->maintenance_cost[i] = maintenance_cost[i];
  }
  worker->position = position;
  return worker;
}

// Fonction pour assigner une position à un employé
vois assign_position(struct worker_t* worker, struct position_t* position) {
  worker->position = position;
}

// Fonction pour calculer le coût d'entretien d'un employé
unsigned int* get_worker_maintenance_cost(struct worker_t* worker) {
  return worker->maintenance_cost;
}
