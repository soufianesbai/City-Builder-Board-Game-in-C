#include <stdio.h>

#include "game_board.h"
#include "position.h"
#include "player.h"
#include "building.h"
#include "worker.h"

// Fonction pour créer un plateau de jeu vide
void create_game_board(struct game_board_t *board)
{
  for (int i = 0; i < MAX_X; i++)
  {
    for (int j = 0; j < MAX_Y; j++)
    {
      board->grid[i][j].x = i;
      board->grid[i][j].y = j;
    }
  }
}

int place_building(struct game_board_t* board,struct player_t player,struct position_t* pos, struct building_t* building){
  if ((is_valid_position(&pos))&(can_afford(player,building.cost)))
    build_building(&building,&player,&pos);
    buy_building(&player,building.cost);
    is_valid_position(&pos) = 0;
}
    
int main(){
  struct game_board_t board ;
  struct player_t player ;
  struct position_t pos = {1,2};

  create_game_board(&board);
  
  printf("%d\ %d \n", board.grid[1][2].x,board.grid[1][2].y);
  


}
  
  
    
>>>>>>> refs/remotes/origin/master
