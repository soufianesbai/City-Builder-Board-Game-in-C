#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>
#include "building.h"
#include "resource.h"
#include"player.h"
#include "position.h"
#include"board.h"
int main(int argc ,char* argv[]) {
      
     int num_player =argc-1 ; //on écrit en arguments les noms des joueurs
     struct player_t player[argc-1];//tableau des joueurs
     for(int i =0 ;i<=argc-1;i++){
     player[i].name=argv[i+1];//remplir le champ "name" par les noms donnés en input
 for (int i = 0; i<=num_player; i++) {
        printf("Joueur %d : %s\n", i + 1, player[i].name);
    }



     return 1;
   
     }
}

  
