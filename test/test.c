#include<stdio.h>

#include "test_building.h"
#include "test_board.h"
#include "test_player.h"
#include "test_building.h"
#include "test_worker.h"
#include "test_achievement1.h"
#include "test_achievement2.h"

int main(){
  test_building();
  test_player();
  test_worker();
  test_board();
  test_achievement1();
  test_achievement2();
}