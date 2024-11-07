#include<stdio.h>
#include "color.h"

const char* color_start(enum color_t c){
  switch(c){
  case BLACK : return "\x1b[30m" ;
  case WHITE : return "\x1b[97m" ;
  case ORANGE : return "\x1b[38;5;214m" ;
  case PINK : return "\x1b[38;5;213m" ;
  case VIOLET : return "\x1b[35m" ;
  case YELLOW : return "\x1b[93m" ;
  case BLUE : return "\x1b[34m" ;
  case BROWN : return "\x1b[38;5;130m" ;
  case GREEN : return "\x1b[32m" ;
  case RED : return "\x1b[31m" ;
  case SHINY : return "\x1b[1;93m" ;
  default : return "\x1b[0m" ;
  }
}

const char* color_stop(){
  return  "\x1b[0m" ;
}

const char* color_to_string(enum color_t c){
  switch(c){
  case BLACK : return "BLack" ;
  case WHITE : return "White" ;
  case ORANGE : return "Orange" ;
  case PINK : return "Pink" ;
  case VIOLET : return "Violet" ;
  case YELLOW : return "Yellow" ;
  case BLUE : return "Blue" ;
  case BROWN : return "Brown" ;
  case GREEN : return "Green" ;
  case RED : return "Red" ;
  case SHINY : return "Shiny" ;
  default: return "Unknown Color"; 
  }
}

/*
int main (int argc ,char* argv[]){
  printf("%s azul %s normal \n ",color_start(9),color_stop()) ;
  return 0;
}
*/
