#include "resource.h"
#include "color.h"
#include<stdio.h>

const char* resource_to_string(enum resource_t r){
  switch(r){
  case NOTHING : return "NOTHING" ;
  case CORN : return "CORN" ;
  case FISH : return "FISH" ;
  case WOOD : return "WOOD" ;
  case STONE : return "STONE" ;
  case GOLD : return "GOLD" ;
  case RUBY : return "RUBY" ;
  case SILVER : return "SILVER" ;
  case SAPPHIRE : return "SAPHIRE" ;
  case EMERALD : return "EMERALD" ;
  default: return "Unknown"; 
  }
}

const char* resource_to_short_string(enum resource_t r){
  switch(r){
  case NOTHING : return "N" ;
  case CORN : return "C" ;
  case FISH : return "F" ;
  case WOOD : return "W" ;
  case STONE : return "S" ;
  case GOLD : return "G" ;
  case RUBY : return "R" ;
  case SILVER : return "SI" ;
  case SAPPHIRE : return "SA" ;
  case EMERALD : return "E" ;
  default: return "Unknown";
    }
}
const char* resource_color_start(enum resource_t r){
  switch (r) {
  case NOTHING: return "\x1b[0m";       // Réinitialiser la couleur
  case CORN: return "\x1b[33m";         // Jaune pour le maïs
  case FISH: return "\x1b[34m";         // Bleu pour le poisson
  case WOOD: return "\x1b[32m";         // Vert pour le bois
  case STONE: return "\x1b[37m";        // Gris pour la pierre
  case GOLD: return "\x1b[33m";         // Jaune doré pour l'or
  case RUBY: return "\x1b[31m";         // Rouge pour le rubis
  case SILVER: return "\x1b[37m";       // Gris clair pour l'argent
  case SAPPHIRE: return "\x1b[36m";      // Bleu clair pour le saphir
  case EMERALD: return "\x1b[32m";      // Vert clair pour l'émeraude
  default: return "\x1b[0m";            // Réinitialiser la couleur pour une valeur inconnue
  }
}

const char* resource_color_stop(){
  return "\x1b[0m";
}

int resource_le_than(unsigned int r1[NUM_RESOURCES],unsigned int r2[NUM_RESOURCES]){
  for(int i = 0; i < NUM_RESOURCES; i++) {
    if (r1[i] > r2[i]) return 1;
  }
  return 0;
}
 
void resource_add(unsigned int r1[NUM_RESOURCES],unsigned int r2[NUM_RESOURCES],unsigned int res[NUM_RESOURCES]){
  for(int i = 0; i < NUM_RESOURCES; i++){
    res[i] =r1[i] + r2[i] ;
  }
}
 
void resource_sub(unsigned int r1[NUM_RESOURCES],
                  unsigned int r2[NUM_RESOURCES],
                  unsigned int res[NUM_RESOURCES]){
  while (resource_le_than(r1, r2)){
      for(int i = 0; i < NUM_RESOURCES; i++){
          res[i] = r1[i] - r2[i] ;
      }
  }
}



  
			    



