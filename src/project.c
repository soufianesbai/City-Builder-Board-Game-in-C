#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>
#include "position.h"
#include"board.h"
#include<string.h>
#define NUM_ROUNDS 3

struct game_board_t board ;
void recuperer_ressources (struct game_board_t board,struct position_t *pos,struct player_t){
  resource_add(player.ressources,board.ressources[position_x(pos)][position_y(pos)],player.ressources);
}
    
  

int main(int argc ,char* argv[]) {
  

     int num_player =argc-1 ; //on écrit en arguments les noms des joueurs
     struct player_t player[argc-1];//tableau des joueurs
 for(int i =0 ;i<argc-1;i++){
       strcpy(player[i].name,argv[i+1]);//remplir le champ "name" par les noms donnés en input
       for (int j= 0; j < NUM_RESOURCES; j++)
       {
        player[i].resources[j] = 0;
        }
      for (int j = 0; j < MAX_WORKERS_PER_PLAYER; j++)
       {
        player[i].workers[j] = (struct worker_t){0}; // Initialisation des employés à 0
       }
      for (int j = 0; j < MAX_BUILDINGS_PER_PLAYER; j++)
      {
        player[i].buildings[j] = (struct building_t){0}; // Initialisation des bâtiments à 0
      }

 }
 // 
 for (int i = 0; i<num_player; i++) {
        printf("Joueur %d : %s\n",i+1, player[i].name);

 }

	return 1;
}


  
