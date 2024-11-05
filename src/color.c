#include<stdio.h>
#include "color.h"

const char* color_start(enum color_t c){
  switch(c){
  case 0 :
    return "\x1b[30m" ;
  case 1 :
    return "\x1b[37m" ;
  case 2 :
    return "\x1b[33m" ;
  case 3 :
    return "\x1b[95m" ;
  case 4 :
    return "\x1b[35m" ;
  case 5 :
    return "\x1b[33m" ;
  case 6 :
    return "\x1b[34m" ;
  case 7 :
    return "\x1b[0;33m " ;
  case 8 :
    return "\x1b[32m" ;
  case 9 :
    return "\x1b[31m" ;
  case 10 :
    return "\x1b[93m" ;
  default :
    return "\x1b[0m" ;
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

int main (int argc ,char* argv[]){
  printf("%s azul %s normal \n ",color_start(RED),color_stop()) ;
  return 0;
}
