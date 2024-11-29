#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "worker.h"
#include "position.h"

// Fonction pour initialiser un employé avec un nom et des coûts
void initialize_worker(struct worker_t *worker, char *name, unsigned int maintenance_cost[NUM_RESOURCES], struct position_t *position)
{
  strncpy(worker->name, name, MAX_NAME_LENGTH - 1);
  worker->name[MAX_NAME_LENGTH - 1] = '\0';

  for (int i = 0; i < NUM_RESOURCES; i++)
  {
    worker->maintenance_cost[i] = maintenance_cost[i];
  }
  worker->position = position;
}

// Fonction pour assigner une position à un employé
void assign_position(struct worker_t *worker, struct position_t *position)
{
  worker->position = position;
}

// Fonction pour calculer le coût d'entretien d'un employé
unsigned int *get_worker_maintenance_cost(struct worker_t *worker)
{
  return worker->maintenance_cost;
}
