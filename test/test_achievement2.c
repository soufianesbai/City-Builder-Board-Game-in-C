#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "color.h"
#include "position.h"
#include "resource.h"
#include "board.h"

void test_clusters_cost() {
    board_t board;
    init_board(&board);
    init_positions(0);

    mine_t mines[MAX_POSITIONS/4];
    int num_mines = MAX_POSITIONS / 4;
    int mines_placed = 0;

    enum resource_t mine_types[4] = {CORN, FISH, WOOD, STONE};
    int mine_type_index = 0;

    for (int i = 0; i < num_mines; i++) {
        struct position_t *position = POS(i, i);
        if (board.grid[PX(position)][PY(position)].type == EMPTY && valid_mine(&board, position))
        {
            mine_t *mine = &mines[mines_placed++];
            mine->type = mine_types[mine_type_index];
            mine_type_index = (mine_type_index + 1) % 4;
            mine->position = position;
            place_mine(&board, position, mine);
        }
    }
    /*
    player_t players[MAX_PLAYERS];
    show_board(&board, players);
    */
    int mines_cost = 16;
    int result = clusters_cost(mines);
    assert(result == mines_cost);

}

void test_achievement2() {
    printf("-----------------------Testing achievement 2-----------------------\n");
    test_clusters_cost();
    printf("test_clusters_sizes %spassed the test successfully%s\n", color_start(GREEN), color_stop());

    printf("%sAll achievement 2 tests passed successfully!%s\n", color_start(GREEN), color_stop());
}