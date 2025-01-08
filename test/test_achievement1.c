#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "position.h"
#include "board.h"

void test_list_neighbors_normal() {
    board_t board;
    init_board(&board);
    init_positions(0);
    for (int x = 0; x < MAX_X; x++) {
        for (int y = 0; y < MAX_Y; y++) {
            struct position_t *position = POS(x, y);
            struct position_t *neighbors[MAX_NEIGHBORS];
            list_neighbors(position, neighbors);
            /*
            printf("Pour la position (%d, %d) les voisins sont : \n", PX(position), PY(position));
            int i = 0;
            while (i < MAX_NEIGHBORS && neighbors[i] != NULL && is_valid_position(neighbors[i])) {
                printf("000Le voisin %d est à la position (%d, %d)\n", i, PX(neighbors[i]), PY(neighbors[i]));
                i++;         
            }
            */
            static const int dx[MAX_NEIGHBORS] = {1, -1, 0, 0, 1, -1, 1, -1};
            static const int dy[MAX_NEIGHBORS] = {0, 0, 1, -1, 1, -1, -1, 1};
            int j = 0;
            int k = 0;
            while (k < MAX_NEIGHBORS && neighbors[k] != NULL && is_valid_position(neighbors[k]))  {
                struct position_t *neighbor_position = POS(PX(position) + dx[j], PY(position) + dy[j]);
                if (neighbor_position != NULL && is_valid_position(neighbor_position)) {
                    /*
                    printf("111Le voisin %d est à la position (%d, %d)\n", i, PX(neighbors[k]), PY(neighbors[k]));
                    printf("222Le voisin %d est à la position (%d, %d)\n", i, PX(position) + dx[j], PY(position) + dy[j]);
                    printf("Pour la position (%d, %d) on traite le voisin %d\n", PX(position), PY(position), j);
                    printf("On compare si PX(neighbors[%d]) = %d est égal à (PX(position) + dx[%d])) = %d\n", j, PX(neighbors[k]), j, (PX(position) + dx[j]));
                    printf("On compare si PY(neighbors[%d]) = %d est égal à (PY(position) + dy[%d])) = %d\n", j, PY(neighbors[k]), j, (PY(position) + dy[j]));
                    */
                    assert((PX(neighbors[k]) == (PX(position) + dx[j])) && (PY(neighbors[k]) == (PY(position) + dy[j])));
                    k++;   
                }   
                j++;   
            }
        }
    }
}

void test_list_neighbors_distance_2() {
    board_t board;
    init_board(&board);
    init_positions(1);
    for (int x = 0; x < MAX_X; x++) {
        for (int y = 0; y < MAX_Y; y++) {
            struct position_t *position = POS(x, y);
            struct position_t *neighbors[MAX_NEIGHBORS];
            list_neighbors(position, neighbors);
            static const int dx[MAX_NEIGHBORS] = {2, -2, 0, 0, 2, -2, 2, -2};
            static const int dy[MAX_NEIGHBORS] = {0, 0, 2, -2, 2, -2, -2, 2};
            int j = 0;
            int k = 0;
            while (k < MAX_NEIGHBORS && neighbors[k] != NULL && is_valid_position(neighbors[k]))  {
                struct position_t *neighbor_position = POS(PX(position) + dx[j], PY(position) + dy[j]);
                if (neighbor_position != NULL && is_valid_position(neighbor_position)) {
                    assert((PX(neighbors[k]) == (PX(position) + dx[j])) && (PY(neighbors[k]) == (PY(position) + dy[j])));
                    k++;   
                }   
                j++;   
            }
        }
    }
}

void test_list_neighbors_torique() {
    board_t board;
    init_board(&board);
    init_positions(2);
    for (int x = 0; x < MAX_X; x++) {
        for (int y = 0; y < MAX_Y; y++) {
            struct position_t *position = POS(x, y);
            struct position_t *neighbors[MAX_NEIGHBORS];
            list_neighbors(position, neighbors);
            static const int dx[MAX_NEIGHBORS] = {1, -1, 0, 0, 1, -1, 1, -1};
            static const int dy[MAX_NEIGHBORS] = {0, 0, 1, -1, 1, -1, -1, 1};
            int j = 0;
            int k = 0;
            while (k < MAX_NEIGHBORS && neighbors[k] != NULL && is_valid_position(neighbors[k]))  {
                struct position_t *neighbor_position = POS((PX(position) + dx[j] + MAX_X) % MAX_X, (PY(position) + dy[j] + MAX_Y) % MAX_Y);
                if (neighbor_position != NULL && is_valid_position(neighbor_position)) {
                    assert((PX(neighbors[k]) == ((PX(position) + dx[j] + MAX_X) % MAX_X)) && (PY(neighbors[k]) == ((PY(position) + dy[j] + MAX_Y) % MAX_Y)));
                    k++;   
                }   
                j++;   
            }
        }
    }
}

void test_init_board_infernal() {
    board_t board;
    init_board_infernal(&board);

    for (unsigned int i = 0; i < MAX_X; i++)
    {
        for (unsigned int j = 0; j < MAX_Y; j++)
        {
            if (i % 2 != 0 && j % 2 != 0) {
                assert(board.grid[i][j].type == INVALID); 
                assert(board.grid[i][j].data == NULL); 
                assert(PX(board.grid[i][j].position) == i); 
                assert(PY(board.grid[i][j].position) == j); 
                assert(board.grid[i][j].position == POS(i, j)); 
            } else {
                assert(board.grid[i][j].type == EMPTY); 
                assert(board.grid[i][j].data == NULL); 
                assert(PX(board.grid[i][j].position) == i); 
                assert(PY(board.grid[i][j].position) == j); 
                assert(board.grid[i][j].position == POS(i, j)); 
            }
        }
    }
}

void test_list_neighbors_infernal() {
    board_t board;
    init_board(&board);
    init_positions(3);
    for (int x = 0; x < MAX_X; x++) {
        for (int y = 0; y < MAX_Y; y++) {
            struct position_t *position = POS(x, y);
            struct position_t *neighbors[MAX_NEIGHBORS];
            list_neighbors(position, neighbors);
            static const int dx[MAX_NEIGHBORS] = {1, -1, 0, 0, 1, -1, 1, -1};
            static const int dy[MAX_NEIGHBORS] = {0, 0, 1, -1, 1, -1, -1, 1};
            int j = 0;
            int k = 0;
            while (k < MAX_NEIGHBORS && neighbors[k] != NULL && is_valid_position(neighbors[k]))  {
                struct position_t *neighbor_position = POS(PX(position) + dx[j], PY(position) + dy[j]);
                if (neighbor_position != NULL && is_valid_position(neighbor_position) && ((PX(neighbor_position) % 2 == 0) || (PY(neighbor_position) % 2 == 0))){
                    assert((PX(neighbors[k]) == (PX(position) + dx[j])) && (PY(neighbors[k]) == (PY(position) + dy[j])));
                    k++;   
                }   
                j++;   
            }
        }
    }
}


void test_achievement1() {
    printf("-----------------------Testing achievement 1-----------------------\n");
    test_list_neighbors_normal();
    printf("test_list_neighbors_normal %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    test_list_neighbors_distance_2();
    printf("test_list_neighbors_distance_2 %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    test_list_neighbors_torique();
    printf("test_list_neighbors_torique %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    test_init_board_infernal();
    printf("test_init_board_infernal %spassed the test successfully%s\n", color_start(GREEN), color_stop());
    test_list_neighbors_infernal();
    printf("test_list_neighbors_infernal %spassed the test successfully%s\n", color_start(GREEN), color_stop());

    printf("%sAll achievement 1 tests passed successfully!%s\n", color_start(GREEN), color_stop());
}
