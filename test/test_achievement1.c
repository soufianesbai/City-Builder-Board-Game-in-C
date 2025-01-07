/*#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "position.h"
#include"board.h"

void test_list_neighbors_normal(){
    board_t board;
    init_board(&board);
    init_positions(0);
    for (int x = 0; x < MAX_X; x++) {
        for (int y = 0; y < MAX_Y; y++) {
            struct position_t *position = POS(x, y);
            struct position_t *neighbors[MAX_NEIGHBORS];
            list_neighbors(position, neighbors);
            printf("Pour la position (%d, %d) les voisins sont : \n", PX(position), PY(position));
            int i = 0;
            while (is_valid_position(neighbors[i])) {
                printf("Le voisin %d est à la position (%d, %d)\n", i, PX(neighbors[i]), PY(neighbors[i]));
                i++;         
            }
            static const int dx[MAX_NEIGHBORS] = {1, -1, 0, 0, 1, -1, 1, -1};
            static const int dy[MAX_NEIGHBORS] = {0, 0, 1, -1, 1, -1, -1, 1};
            int j = 0;
            while (is_valid_position(neighbors[j]))  {
                if (((PX(position) + dx[j]) > 0) && ((PY(position) + dy[j]) > 0)) {
                    printf("Pour la position (%d, %d) on traite le voisin %d\n", PX(position), PY(position), j);
                    printf("On compare si PX(neighbors[%d]) = %d est égal à (PX(position) + dx[%d])) = %d\n", j, PX(neighbors[j]), j, (PX(position) + dx[j]));
                    printf("On compare si PY(neighbors[%d]) = %d est égal à (PY(position) + dy[%d])) = %d\n", j, PY(neighbors[j]), j, (PY(position) + dy[j]));
                    assert((PX(neighbors[j]) == (PX(position) + dx[j])) && (PY(neighbors[j]) == (PY(position) + dy[j])));
                }
                j++;         
            }
        }
    }
}*/
/*
void test_list_neighbors_torique(){
    init_positions(1);
    board_t board;
    init_board(&board);
    struct position_t *position = POS(2, 2);
    struct position_t *neighbors[MAX_NEIGHBORS];
    list_neighbors(position, neighbors);
    for (int i = 0; i < MAX_NEIGHBORS; i++) {
        printf("Neighbors %d at position : (%d, %d)\n", i, PX(neighbors[i]), PY(neighbors[i]));
    }
}
void test_list_neighbors_distance_2(){
    board_t board;
    init_board(&board);
    struct position_t *position = POS(2, 2);
    struct position_t *neighbors[MAX_NEIGHBORS];
    list_neighbors_distance_2(position, neighbors);
    for (int i = 0; i < MAX_NEIGHBORS; i++) {
        printf("Neighbors %d at position : (%d, %d)\n", i, PX(neighbors[i]), PY(neighbors[i]));
    }
}
*/
/*
void test_achievement1(){
    printf("Test achiev 1");
    void test_list_neighbors_normal();
    void test_list_neighbors_distance_2();
    void test_list_neighbors_torique();
}
*/