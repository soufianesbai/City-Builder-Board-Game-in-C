#include<stdio.h>
#include<stdlib.h>
enum color_t {
  BLACK      = 0,
  WHITE      = 1,
  ORANGE     = 2,
  PINK       = 3,
  VIOLET     = 4,
  YELLOW     = 5,
  BLUE       = 6,
  BROWN      = 7,
  GREEN      = 8,
  RED        = 9,
  SHINY      = 10,
  MAX_COLORS = 11,
};
const char* color_start(enum color_t c){
  switch(c){
  case 0 :
    return  "\x1b[30m" ;
  case 1 :
    return "\x1b[37m" ;
  case 8 :
    return "\x1b[32m" ;
}
}
const char* color_stop(){
  return  "\x1b[0m" ;
}
int main (int argc ,char* argv){
  printf("%s azul %s normal \n ",color_start(GREEN),color_stop()) ;
  return 0;
}
