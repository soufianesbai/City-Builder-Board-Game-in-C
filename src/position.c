#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "position.h"

struct position_t
{
    unsigned int x;
    unsigned int y;
};

static int board_type;

 void init_positions(unsigned int seed) {
    board_type = seed;
 }

static struct position_t positions[MAX_X][MAX_Y];

struct position_t *make_position(unsigned int x, unsigned int y)
{
    if (x < MAX_X && y < MAX_Y)
    {
        positions[x][y].x = x;
        positions[x][y].y = y;
        return &positions[x][y];
    }
    return NULL; 
}

struct position_t *make_invalid_position()
{
    static struct position_t invalid_position; 
    invalid_position.x = rand() % (MAX_X) + MAX_X; 
    invalid_position.y = rand() % (MAX_Y) + MAX_Y; 
    return &invalid_position;                   
}

unsigned int position_x(const struct position_t *p)
{
    return p ? p->x : 0; 
}

unsigned int position_y(const struct position_t *p)
{
    return p ? p->y : 0;
}

void position_to_string(const struct position_t *p, char *buf)
{
    if (p && buf) 
    {
        snprintf(buf, MAX_POS_STR - 1, "(%u, %u)", p->x, p->y); 
    }
}


int is_valid_position(const struct position_t *p)
{
    return (p != NULL && p->x < MAX_X && p->y < MAX_Y); 
}

void list_neighbors/*_normal*/(const struct position_t *p, struct position_t **ns)
{
    static const int dx[MAX_NEIGHBORS] = {1, -1, 0, 0, 1, -1, 1, -1};
    static const int dy[MAX_NEIGHBORS] = {0, 0, 1, -1, 1, -1, -1, 1};

    int count = 0;
    for (int i = 0; i < MAX_NEIGHBORS; i++)
    {
        unsigned int x = p->x + dx[i]; 
        unsigned int y = p->y + dy[i]; 

        if (x < MAX_X && y < MAX_Y)
        {                                              
            struct position_t *neighbor = POS(x, y); 
            if (neighbor && is_valid_position(neighbor))
            {
                ns[count++] = neighbor; 
            }
        }
    }

    if (count < MAX_NEIGHBORS) {
        for (int i = count; i < MAX_NEIGHBORS; i++)
        {
            ns[i] = make_invalid_position(); 
        }
    }
}
/*
void list_neighbors_distance_2(const struct position_t *p, struct position_t **ns)
{
    static const int dx[MAX_NEIGHBORS] = {2, -2, 0, 0, 2, -2, 2, -2};
    static const int dy[MAX_NEIGHBORS] = {0, 0, 2, -2, 2, -2, -2, 2};

    int count = 0;
    for (int i = 0; i < MAX_NEIGHBORS; i++) 
    {
        unsigned int x = p->x + dx[i]; 
        unsigned int y = p->y + dy[i]; 

        if (x < MAX_X && y < MAX_Y)  
        {                                              
            struct position_t *neighbor = POS(x, y); 
            if (neighbor && is_valid_position(neighbor))
            {
                ns[count++] = neighbor;  
            }
        }
    }

    if (count < MAX_NEIGHBORS) {
        for (int i = count; i < MAX_NEIGHBORS; i++)
        {
            ns[i] = make_invalid_position(); 
        }
    }
}

void list_neighbors_torique(const struct position_t *p, struct position_t **ns)
{
    static const int dx[MAX_NEIGHBORS] = {1, -1, 0, 0, 1, -1, 1, -1};
    static const int dy[MAX_NEIGHBORS] = {0, 0, 1, -1, 1, -1, -1, 1};

    int count = 0;
    for (int i = 0; i < MAX_NEIGHBORS; i++)  
    {
        int x = (p->x + dx[i] + MAX_X) % MAX_X;  
        int y = (p->y + dy[i] + MAX_Y) % MAX_Y;  

        struct position_t *neighbor = POS(x, y); 
        if (neighbor && is_valid_position(neighbor))
        {
            ns[count++] = neighbor;  
        }
    }

    if (count < MAX_NEIGHBORS) {
        for (int i = count; i < MAX_NEIGHBORS; i++)
        {
            ns[i] = make_invalid_position(); 
        }
    }
}

void list_neighbors_infernal(const struct position_t *p, struct position_t **ns)
{
    static const int dx[MAX_NEIGHBORS] = {1, -1, 0, 0, 1, -1, 1, -1};
    static const int dy[MAX_NEIGHBORS] = {0, 0, 1, -1, 1, -1, -1, 1};

    int count = 0;
    for (int i = 0; i < MAX_NEIGHBORS; i++)
    {
        unsigned int x = p->x + dx[i]; 
        unsigned int y = p->y + dy[i]; 

        if (x < MAX_X && y < MAX_Y && (x % 2 == 0 || y % 2 == 0))
        {                                              
            struct position_t *neighbor = POS(x, y); 
            if (neighbor && is_valid_position(neighbor))
            {
                ns[count++] = neighbor; 
            }
        }
    }

    if (count < MAX_NEIGHBORS) {
        for (int i = count; i < MAX_NEIGHBORS; i++)
        {
            ns[i] = make_invalid_position(); 
        }
    }
}

void list_neighbors(const struct position_t* p, struct position_t** ns) {
  switch(board_type) {
  case 0:
    list_neighbors_normal(p,ns);
    break;
  case 1:
    list_neighbors_distance_2(p,ns);
    break;
  case 2:
    list_neighbors_torique(p,ns);
    break;
  case 3:
    list_neighbors_infernal(p,ns);
    break;
  }  
}
*/