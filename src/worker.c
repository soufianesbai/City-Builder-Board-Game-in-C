#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "color.h"
#include "position.h"
#include "resource.h"
#include "worker.h"

void init_worker(worker_t *worker) {
    int init_worker_resources;
    do {
         init_worker_resources = rand() % (NUM_RESOURCES-1);
    } while (init_worker_resources == 0);
    memset(worker->maintenance_cost, 0, sizeof(worker->maintenance_cost));
    worker->maintenance_cost[init_worker_resources] = 1;
    worker->position = NULL;
}