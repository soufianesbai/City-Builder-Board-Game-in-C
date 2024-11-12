#include <stdio.h>
#include <stdlib.h>
#include "position.h"

struct position_t {
  unsigned int x ;
  unsigned int y ;
};

static struct position_t positions[MAX_POSITIONS];

void init_positions(unsigned int seed) {
    srand(seed);

    for (int i = 0; i < MAX_POSITIONS; i++) {
        positions[i].x = rand() % MAX_X;  
        positions[i].y = rand() % MAX_Y;  
    }
}

struct position_t* make_position(unsigned int x, unsigned int y){
  struct position_t* p ;
  if (p != NULL) {
    p->x = x;
    p->y = y;
  }
  return p ;
}

struct position_t* make_invalid_position(){
  struct position_t* p;
  if (p != NULL) {
    int x, y;
    do {
      x = rand() % 10;
      y = rand() % 10;
    }
    while (x < MAX_X || y < MAX_Y);
    p->x = x;
    p->y = y;
    return p;
  }
  return NULL;
}

unsigned int position_x(const struct position_t* p) {
  if ( p != NULL )
    return (unsigned int)(p->x) ;
  return 0;
}

unsigned int position_y(const struct position_t* p) {
  if ( p != NULL ) 
    return (unsigned int)(p->y) ;
  return 0;
}

void position_to_string(const struct position_t* p, char* buf) {
  if (p != NULL && buf != NULL) {
    snprintf(buf, MAX_POS_STR-1, "(%u, %u)", p->x, p->y);
  }
}

int is_valid_position(const struct position_t* p){
  return (p != NULL && p->x < MAX_X && p->y < MAX_Y);
}

void list_neighbors(const struct position_t* p, struct position_t** ns) {
    ns[0] = make_position(p->x + 1, p->y);   
    ns[1] = make_position(p->x - 1, p->y);    
    ns[2] = make_position(p->x, p->y + 1);   
    ns[3] = make_position(p->x, p->y - 1);   
    ns[4] = make_position(p->x + 1, p->y + 1); 
    ns[5] = make_position(p->x - 1, p->y - 1); 
    ns[6] = make_position(p->x - 1, p->y + 1);
    ns[7] = make_position(p->x + 1, p->y - 1);
    
    for (int i = 0; i < MAX_NEIGHBORS; i++) {
      if (ns[i] != NULL && !is_valid_position(ns[i])) {
	free(ns[i]);
	ns[i] = NULL;
      }
    }
}

  

