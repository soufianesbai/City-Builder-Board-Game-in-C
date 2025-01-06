#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "color.h"
#include "position.h"
#include "resource.h"
#include "board.h"

#define NUM_ROUNDS 4

int main(int argc, char *argv[])
{
  int i = 1;
  int seed = 42;
  unsigned int num_players = 4;
  int c = 0;
  while (i < argc)
  {
    if ((strcmp(argv[i], "-s") == 0) && (i < argc - 1)) {
      seed = atoi(argv[i + 1]);
      i++;
    }
    if ((strcmp(argv[i], "-p") == 0) && (i < argc - 1)) {
      num_players = atoi(argv[i + 1]);
      i++;
    }
    if ((strcmp(argv[i], "-c") == 0) && (i < argc - 1))
      c = atoi(argv[i + 1]);
    i++;
  }

  board_t board;

  srand(seed);
  init_positions(c);
  game_loop(&board, num_players, c);

  return 0;
}
