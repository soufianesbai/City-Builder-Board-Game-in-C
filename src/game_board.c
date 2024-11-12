#include <stdio.h>

#include "game_board.h"
#include "position.h"
#include "player.h"
#include "building.h"
#include "worker.h"

// Fonction pour créer un plateau de jeu vide
void create_game_board(struct game_board_t* board) {
  for (int i = 0; i < MAX_X * MAX_Y
