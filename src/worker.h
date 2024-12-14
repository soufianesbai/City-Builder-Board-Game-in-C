#ifndef WORKER_H
#define WORKER_H

#include "color.h"
#include "position.h"
#include "resource.h"

#define MAX_WORKERS_PER_PLAYER 6
#define MAX_NAME_LENGTH 50

typedef struct
{
  unsigned int maintenance_cost[NUM_RESOURCES];
  struct position_t *position;
} worker_t;

void init_worker(worker_t *worker);

#endif // WORKER_H