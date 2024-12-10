#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "color.h"
#include "position.h"
#include "resource.h"
#include "player.h"
#include "board.h"

#define NUM_ROUNDS 4

int main(int argc, char *argv[])
{
  int i = 1;
  int seed = 42;
  unsigned int num_players = 4;
  //int c = 0;
  while (i < argc)
  {
    if ((strcmp(argv[i], "-s") == 0) && (i < argc - 1)) {
      seed = atoi(argv[i + 1]);
      i++;
    } else if ((strcmp(argv[i], "-p") == 0) && (i < argc - 1)) {
      num_players = atoi(argv[i + 1]);
      i++;
    }
    i++;
    /*if ((strcmp(argv[i], "-c") == 0) && (i < argc - 1))
      c = atoi(argv[i + 1]);*/
  }

  board_t board;
  player_t *players[MAX_PLAYERS];

  srand(seed);
  game_loop(&board, players, num_players);

  return 0;
}
