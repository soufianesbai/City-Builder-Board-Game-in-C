#include "resource.h"
#include "color.h"
#include<stdio.h>

const char* resource_to_string(enum resource_t r){
  char* a[10] = {"NOTHING","CORN","FISH","WOOD","STONE","GOLD","RUBY","SILVER","SAPHIRE","EMERALD"};
  return a[r];
}
const char* resource_to_short_string(enum resource_t r){
   char* a[10] = {"N","C","F","W","S","G","R","S","S","E"};
   return a[r] ;
 }
const char* resource_color_start(enum resource_t r){
  return color_start(r);
}
const char* resource_color_stop(){
  return  "\x1b[0m";
}
int main(){
  printf("%s et %s %s yes %s",resource_to_short_string(5),resource_to_string(6),resource_color_start(6),resource_color_stop());
}
