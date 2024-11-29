#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "../src/position.h"
/*
extern struct position_t *random_positions[MAX_POSITIONS];

// Fonction pour libérer la mémoire allouée pour les positions
void free_positions(struct position_t *random_positions[])
{
    for (int i = 0; i < MAX_POSITIONS; i++)
    {
        free(random_positions[i]); // Libérer chaque position
    }
}
*/
int main()
{ /*
   // Seed for random generation
   unsigned int seed = 42;

   // Initialize the random positions
   init_positions(random_positions, seed);

   // Display initialized random positions
   printf("Random positions initialized:\n");
   for (int i = 0; i < MAX_POSITIONS; i++)
   {
       if (random_positions[i] != NULL)
       {
           printf("Position %d: (%u, %u)\n", i, position_x(random_positions[i]), position_y(random_positions[i]));
       }
       else
       {
           printf("Position %d: Invalid\n", i);
       }
   }
  */
    // Test creating valid positions
    printf("\nTesting creation of valid positions:\n");
    struct position_t *pos1 = make_position(1, 0);
    struct position_t *pos2 = make_position(3, 2);
    struct position_t *pos3 = make_position(2, 1);

    if (pos1 != NULL)
    {
        printf("Position 1: (%u, %u)\n", position_x(pos1), position_y(pos1));
    }
    if (pos2 != NULL)
    {
        printf("Position 2: (%u, %u)\n", position_x(pos2), position_y(pos2));
    }
    if (pos3 != NULL)
    {
        printf("Position 3: (%u, %u)\n", position_x(pos3), position_y(pos3));
    }

    // Test creating an invalid position
    struct position_t *invalid_pos = make_invalid_position();
    printf("\nTesting creation of an invalid position:\n");
    if (invalid_pos != NULL)
    {
        printf("Invalid Position: (%u, %u)\n", position_x(invalid_pos), position_y(invalid_pos));
    }

    // Test the validity of positions
    printf("\nTesting position validity:\n");
    printf("Is Position 1 valid? %s\n", is_valid_position(pos1) ? "Yes" : "No");
    printf("Is Position 2 valid? %s\n", is_valid_position(pos2) ? "Yes" : "No");
    printf("Is Position 3 valid? %s\n", is_valid_position(pos3) ? "Yes" : "No");
    printf("Is Invalid Position valid? %s\n", is_valid_position(invalid_pos) ? "Yes" : "No");

    // Test converting positions to strings
    printf("\nTesting position_to_string function:\n");
    char pos_str[MAX_POS_STR];
    if (pos1)
    {
        position_to_string(pos1, pos_str);
        printf("Position 1 as string: %s\n", pos_str);
    }

    if (invalid_pos)
    {
        position_to_string(invalid_pos, pos_str);
        printf("Invalid Position as string: %s\n", pos_str);
    }

    // Test listing neighbors of a position
    printf("\nTesting list_neighbors function:\n");
    struct position_t *neighbors[MAX_NEIGHBORS];
    list_neighbors(pos1, neighbors);
    printf("Neighbors of Position 1:\n");
    for (int i = 0; i < MAX_NEIGHBORS; i++)
    {
        if (is_valid_position(neighbors[i]))
        {
            printf("Neighbor %d: (%u, %u)\n", i, position_x(neighbors[i]), position_y(neighbors[i]));
        }
        else
        {
            printf("Neighbor %d: Invalid\n", i);
        }
    }
    /*
        // Free allocated memory
        free_positions(random_positions);
        printf("\nMemory for random positions has been freed.\n");
    */
    return 0;
}
