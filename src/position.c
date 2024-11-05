#include "position.h"
struct position_t {
  int x ;
  int y ;
};
struct position_t* make_position(unsigned int x, unsigned int y){
  struct position p = {x,y} ;
  return &p ;
}
struct position_t* make_invalid_position(){
  struct position p ={maxX ,maxY} ;
}
