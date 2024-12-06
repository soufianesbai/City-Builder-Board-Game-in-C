#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "color.h"
#include "position.h"
#include "resource.h"
#include "worker.h"
#include "building.h"
#include "player.h"
#include "board.h"
#include "placement.h"

#define NUM_ROUNDS 4

int main(int argc, char *argv[])
{
  int i = 1;
  int seed;
  unsigned int num_players;
  int c = 0;
  while (i < argc)
  {
    if ((strcmp(argv[i], "-s") == 0) && (i < argc - 1))
      seed = atoi(argv[i + 1]);
    if ((strcmp(argv[i], "-p") == 0) && (i < argc - 1))
      num_players = atoi(argv[i + 1]);
    if ((strcmp(argv[i], "-c") == 0) && (i < argc - 1))
      c = atoi(argv[i + 1]);
  }

  struct game_board_t board;
  struct player_t players[MAX_PLAYERS];
  struct position_t empty_positions[MAX_X * MAX_Y];

  srand(seed);
  create_game_board(&board);
  init_players(players, num_players);

  return 0;
}