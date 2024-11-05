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
  case 2:
    return 
  case 3:
  case 4:
  case 5:
  case 6:
  case 7:
  case 8:
    return "\x1b[32m" ;
  case 9 :
  case 10:
  case 11:
    return  ;
}
}
const char* color_stop(){
  return  "\x1b[0m" ;
}
const char* color_to_string(enum color_t c){
   case 0 :
    return  "BLACK" ;
  case 1 :
    return "WHITE" ;
  case 2:
    return "ORANGE" ;
  case 3:
    return "PINK" ;
  case 4:
    return "VIOLET" ;
  case 5:
    return "YELLOW" ;
  case 6:
    return "BLUE" ;
  case 7:
    return "BROWN" ;
  case 8:
    return "GREEN" ;
  case 9 :
    return "RED" ;
  case 10:
    return "SHINY" ;

  
int main (int argc ,char* argv){
  printf("%s azul %s normal \n ",color_start(GREEN),color_stop()) ;
  return 0;
}
