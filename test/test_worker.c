#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "color.h"
#include "position.h"
#include "resource.h"
#include "worker.h"

void test_init_worker() {
    worker_t worker;
    init_worker(&worker);

    int worker_maintenance_cost = 0;
    for (int i = 0; i < NUM_RESOURCES; i++) {
        if (worker.maintenance_cost[i] == 1) {
            worker_maintenance_cost++;
        }
    }
    assert(worker_maintenance_cost == 1);  

    assert(worker.position == NULL);

}

void test_worker(){
  printf("-----------------------Testing worker-----------------------\n ");
      test_init_worker();
    printf("init_worker %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    printf("%sAll worker tests passed the test successfully%s\n\n", color_start(GREEN), color_stop());
}
