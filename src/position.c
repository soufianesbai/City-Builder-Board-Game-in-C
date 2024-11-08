#include <stdio.h>
#include "position.h"

struct position_t {
  unsigned int x ;
  unsigned int y ;
};

void init_positions(unsigned int seed){
  srand(seed);
}

struct position_t* make_position(unsigned int x, unsigned int y){
  struct position_t* p = malloc(sizeof(struct position_t));
  p->x = x;
  p->y = y;
  return &p ;
}

struct position_t* make_invalid_position(){
  static struct position_t invalid_position;
  invalid_position.x = MAX_X;
  invalid_position.y = MAX_Y;
  return &invalid_position ;
}

unsigned int position_x(const struct position_t* p) {
  if ( p != NULL )
    return p->x ;
  return 0;
}

unsigned int position_y(const struct position_t* p) {
  if ( p != NULL )
    return p->y ;
  return 0;
}

void position_to_string(const struct position_t* p, char* buf) {
  sprintf(buf, "(%u, %u)", p->x, p->y);
}

int main() {
    struct position_t* pos = make_position(2, 4);
    printf("Position: (%u, %u)\n", position_x(pos), position_y(pos));
    printf("%p \n", make_position(2,4));

    struct position_t* invalid_pos = make_invalid_position();
    printf("Invalid Position: (%u, %u)\n", position_x(invalid_pos), position_y(invalid_pos));

    return 0;
}
