#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>
#include "building.h"
#include "resource.h"
#include"player.h"
#include "position.h"
#include"board.h"
int main(int argc ,char* argv) {
  if (argc > MAX_PLAYERS)
    printf("le nombre de joueurs est supérieur à 4");
    return 0;
  else	      

   int num_player =argc ; //on écrit en arguments les noms des joueurs
   struct player_t player[argc];//tableau des joueurs
   for(int i =0 ;i<=argc;i++){
     player[i].name=argv[i];//remplir le champ "name" par les noms donnés en input
   }
   struct game_board_t board ;
   create_game_board(&board);
 }
  
