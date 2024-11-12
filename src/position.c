#include <stdio.h>
#include <stdlib.h>
#include "position.h"

struct position_t {
  unsigned int x ;
  unsigned int y ;
};

struct position_t random_positions[MAX_POSITIONS];
unsigned int random_position_index = 0 ;


void init_positions(struct position_t random_positions[], unsigned int seed) {
  srand(seed);
  random_position_index =  ;

  for (int i = 0; i < MAX_POSITIONS; i++) {
    random_positions[i].x = rand() % MAX_X;
    random_positions[i].y = rand() % MAX_Y;
    random_position_index++;
  }
}

struct position_t positions[MAX_POSITIONS];
unsigned int position_index = 0 ;

struct position_t* make_position(unsigned int x, unsigned int y){
  if (position_index < MAX_POSITIONS) {
    position[position_index].x = x;
    position[position_index].y = y;
    return &positions[position_index++];
  }
  return NULL;
}

struct position_t* make_invalid_position() {
  static struct position_t p;
  p.x = rand() % (MAX_X + 10);
  p.y = rand() % (MAX_X + 10);

unsigned int position_x(struct position_t* p) {
  if ( p != NULL )
    return (unsigned int)(p->x) ;
  return 0;
}

unsigned int position_y(struct position_t* p) {
  if ( p != NULL ) 
    return (unsigned int)(p->y) ;
  return 0;
}

void position_to_string(struct position_t* p, char* buf) {
  if (p != NULL && buf != NULL) {
    snprintf(buf, MAX_POS_STR-1, "(%u, %u)", p->x, p->y);
  }
}

int is_valid_position(struct position_t* p){
  return (p != NULL && p->x < MAX_X && p->y < MAX_Y);
}

void list_neighbors(struct position_t* p, struct position_t* ns) {
  struct position_t neighbors[] = {
    make_position(p->x + 1, p->y),
    make_position(p->x - 1, p->y),
    make_position(p->x, p->y + 1),
    make_position(p->x, p->y - 1),
    make_position(p->x + 1, p->y + 1),
    make_position(p->x - 1, p->y - 1),
    make_position(p->x - 1, p->y + 1),
    make_position(p->x + 1, p->y - 1)
  };

  int count = 0; // Compteur des voisins valides
  for (int i = 0; i < MAX_NEIGHBORS; i++) {
    if (is_valid_position(neighbors[i])) {
      ns[count] = neighbors[i];
      count++;
    }
  }
}

  

