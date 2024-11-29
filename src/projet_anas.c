#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>
#include "resource.h"
#include "position.h"
#include"board.h"
#include<string.h>
#define NUM_ROUNDS 3

struct game_board_t board ;
void recuperer_ressources (struct game_board_t board,const struct position_t *pos,struct player_t player){
  resource_add(player.resources,board.ressources[position_x(pos)][position_y(pos)],player.resources);
}
void activate_building(struct building_t building , struct player_t player){
  if (can_afford(&player,building.costs))
  // Deduction des ressources du joueur (payer le coût)
    for (int i = 0; i < NUM_RESOURCES; i++) {
        player->resources[i] -= building->costs[i];  // Le joueur paie le coût en ressources
    }
    for (int i = 0; i < NUM_RESOURCES; i++) {
        player->resources[i] += building->supplies[i];  // Le joueur reçoit des ressources
    }

    printf("%s a activé le bâtiment %s et a payé les ressources nécessaires.\n", player.name, building->name);
    else
      printf("%s n'a pas assez de ressources pour activer le bâtiment.\n", player.name);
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
 struct position_t *pos =make_position(2,3);
 struct building_t building={"batiment 1",{4,0,0,0,0,0},{5,3,4,0,2,0},{2,5,2,3,0,0},{1,0,2,5,2,3},pos};
 
  
	return 1;
}

