#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "color.h"
#include "position.h"
#include "resource.h"
#include "board.h"

#define NUM_ROUNDS 4

int main(int argc, char *argv[])
{
  /*
  ----------------------Sans utilisation de getopt----------------------
  int i = 1;
  int seed = 42;
  unsigned int num_players = 4;
  int c = 0;
  while (i < argc)
  {
    if ((strcmp(argv[i], "-s") == 0) && (i < argc - 1)) {
      seed = atoi(argv[i + 1]);
    }
    if ((strcmp(argv[i], "-p") == 0) && (i < argc - 1)) {
      num_players = atoi(argv[i + 1]);
    }
    if ((strcmp(argv[i], "-c") == 0) && (i < argc - 1))
      c = atoi(argv[i + 1]);
    i++;
  }
  */
  int seed = 42;               
  unsigned int num_players = 4; 
  int c = 0;                    

  int opt;
  while ((opt = getopt(argc, argv, "s:p:c:")) != -1) {
    switch (opt) {
    case 's':
      seed = atoi(optarg); 
      break;
    case 'p':
      num_players = atoi(optarg); 
      break;
    case 'c':
      c = atoi(optarg); 
      break;
    default:
      fprintf(stderr, "Usage: %s [-s seed] [-p num_players] [-c config]\n", argv[0]);
      exit(EXIT_FAILURE);
    }
  }

  if (num_players < 2 || num_players > MAX_PLAYERS) {
    fprintf(stderr, "Error: number of players has to be between 2 and %d\n", MAX_PLAYERS);
    exit(EXIT_FAILURE);
  }

  board_t board;

  srand(seed);
  init_positions(c);
  game_loop(&board, num_players, c);

  return 0;
}
