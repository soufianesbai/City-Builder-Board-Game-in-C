#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "color.h"
#include "position.h"
#include "resource.h"
#include "board.h"

#define NUM_ROUNDS 4
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#define MIN(a, b) (((a) < (b)) ? (a) : (b))

void test_init_board() {
    board_t board;
    init_board(&board);

    for (unsigned int i = 0; i < MAX_X; i++) {
        for (unsigned int j = 0; j < MAX_Y; j++) {
            assert(board.grid[i][j].type == EMPTY); 
            assert(board.grid[i][j].data == NULL); 
            assert(PX(board.grid[i][j].position) == i); 
            assert(PY(board.grid[i][j].position) == j); 
            assert(board.grid[i][j].position == POS(i, j)); 
        }
    }
}

void test_place_mine() {
    board_t board;
    init_board(&board);
    struct position_t *position = POS(2, 2);
    mine_t mine;
    place_mine(&board, position, &mine);
    assert(board.grid[2][2].type == MINE); 
    assert(board.grid[2][2].data == &mine); 
}

void test_init_mines() {
    board_t board;
    init_board(&board);
    mine_t mines[MAX_POSITIONS/4];
    init_mines(&board);
    

    int mine_count = 0;
    for (int i = 0; i < MAX_X; i++) {
        for (int j = 0; j < MAX_Y; j++) {
            if (board.grid[i][j].type == MINE) {
                mine_count++;
            }
        }
    }

    assert(mine_count <= MAX_POSITIONS / 4); 
    
    for (int i = 0; i < MAX_POSITIONS / 4 ; i++) {
        printf("Mine %d, Type: %s, Resource Value: %d Position (%d, %d)\n", 
               i, resource_to_string(mines[i].type), mines[i].resources[mines[i].type], PX(mines[i].position), PY(mines[i].position));
        //assert(mines[i].resources[mines[i].type] == 1); 
    }
}

int main() {
    test_init_board();
    printf("init board %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    test_place_mine();
    printf("place mine %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    test_init_mines();
    printf("place mine %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    
    printf("%sAll tests passed!%s\n", color_start(GREEN), color_stop());
    return 0;
}
