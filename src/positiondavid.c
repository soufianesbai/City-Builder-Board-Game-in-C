#include "position.h"

#include <stdio.h>

struct position_t {
  unsigned int x, y;
};

// The positions are stored inside an array of the adequate size
static struct position_t positions[MAX_POSITIONS] = { };
static struct position_t invalid_position = { -1, -1 };

#define IND(x,y) (MAX_X*y + x)

void init_positions(unsigned int seed) {
  (void) seed;
}

struct position_t* make_position(unsigned int x, unsigned int y) {
  // Lazily build positions each time they are accessed
  if ((positions[IND(x,y)].x == x) &&
      (positions[IND(x,y)].y == y))
    return &positions[IND(x,y)];
  else {
    struct position_t r = { x, y };
    if (!is_valid_position(&r))
      return &invalid_position;
    positions[IND(x,y)] = r;
    return &positions[IND(x,y)];
  }
}

struct position_t* make_invalid_position() {
  return &invalid_position;
}

unsigned int position_x(const struct position_t* p) { return p->x; }
unsigned int position_y(const struct position_t* p) { return p->y; }

void position_to_string(const struct position_t* p, char* buf) {
  snprintf(buf, MAX_POS_STR, "(%d,%d)", p->x, p->y);
}

int is_valid_position(const struct position_t* p) {
  return p && (p->x < MAX_X) && (p->y < MAX_Y);
}

void list_neighbors(const struct position_t* p, struct position_t** ns) {
  unsigned int index = 0;
  if (p->y > 0) {
    if (p->x > 0) ns[index++] = make_position(p->x-1, p->y-1);
    ns[index++] = make_position(p->x, p->y-1);
    if (p->x < MAX_X-1) ns[index++] = make_position(p->x+1, p->y-1);
  }
  if (p->x > 0) ns[index++] = make_position(p->x-1, p->y);
  if (p->x < MAX_X-1) ns[index++] = make_position(p->x+1, p->y);
  if (p->y < MAX_Y-1) {
    if (p->x > 0) ns[index++] = make_position(p->x-1, p->y+1);
    ns[index++] = make_position(p->x, p->y+1);
    if (p->x < MAX_X-1) ns[index++] = make_position(p->x+1, p->y+1);
  }
  if (index < MAX_NEIGHBORS)
    ns[index] = make_invalid_position();
}
