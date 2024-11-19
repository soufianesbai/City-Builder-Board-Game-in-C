#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "position.h"

// Declaration of a global array of pointers to store random positions
struct position_t *random_positions[MAX_POSITIONS];

// Function to initialize the array of positions with random valid and unique values
// `seed` is used to initialize the random number generator
void init_positions(struct position_t *random_positions[], unsigned int seed)
{
  srand(seed);
  for (size_t i = 0; i < MAX_POSITIONS; i++)
  {
    struct position_t *new_pos = NULL;
    do
    {
      new_pos = malloc(sizeof(struct position_t));
      if (!new_pos)
      {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
      }
      new_pos->x = rand() % MAX_X;
      new_pos->y = rand() % MAX_Y;
    } while (!unique_position(random_positions, new_pos) || !is_valid_position(new_pos));

    random_positions[i] = new_pos;
  }
}

// Fonction qui vérifie si une position est unique dans le tableau random_positions
bool unique_position(struct position_t *random_positions[], const struct position_t *pos)
{
  for (int i = 0; i < MAX_POSITIONS; i++)
  {
    if (random_positions[i] != NULL &&
        random_positions[i]->x == pos->x &&
        random_positions[i]->y == pos->y)
    {
      return false; // Trouvé un doublon
    }
  }
  return true; // Pas de doublon, la position est unique
}

// Fonction pour libérer la mémoire allouée pour les positions
void free_positions(struct position_t *random_positions[])
{
  for (int i = 0; i < MAX_POSITIONS; i++)
  {
    free(random_positions[i]); // Libérer chaque position
  }
}

// Global array to store valid positions
struct position_t positions[MAX_POSITIONS];

// Index to keep track of the current free position in the array
unsigned int position_index = 0;

// Function to create a position from its coordinates (x, y)
// If space is available, it stores the position in `positions` and returns its address
// If the array is full, it returns NULL
struct position_t *make_position(unsigned int x, unsigned int y)
{
  // Check if there's space available in the `positions` array
  if (position_index < MAX_POSITIONS)
  {
    // Assign x and y coordinates to the position
    positions[position_index].x = x;
    positions[position_index].y = y;
    // Return the address of the newly created position and increment the index
    return &positions[position_index++];
  }
  return NULL; // Return NULL if the array is full
}

// Function to create an invalid position
// This function returns a position that exceeds the valid coordinate limits
struct position_t *make_invalid_position()
{
  static struct position_t invalid_position; // Static declaration so the position persists
  // Generate random invalid coordinates outside of valid ranges
  invalid_position.x = rand() % (MAX_X + 10); // Generates an invalid x-coordinate
  invalid_position.y = rand() % (MAX_X + 10); // Generates an invalid y-coordinate
  return &invalid_position;                   // Return the address of the invalid position
}

// Getter function to retrieve the x-coordinate of a position
// If the position is NULL, it returns 0
unsigned int position_x(const struct position_t *p)
{
  return p ? p->x : 0; // Return 0 if the pointer is NULL
}

// Getter function to retrieve the y-coordinate of a position
// If the position is NULL, it returns 0
unsigned int position_y(const struct position_t *p)
{
  return p ? p->y : 0; // Return 0 if the pointer is NULL
}

// Function to convert a position into a string representation
// Fills the `buf` buffer with a textual representation of the position
void position_to_string(const struct position_t *p, char *buf)
{
  if (p && buf) // Check if both pointers are not NULL
  {
    snprintf(buf, MAX_POS_STR - 1, "(%u, %u)", p->x, p->y); // Format the position as a string
  }
}

// Function to check if a position is valid
// A position is valid if it lies within the limits defined by MAX_X and MAX_Y
int is_valid_position(const struct position_t *p)
{
  return (p != NULL && p->x < MAX_X && p->y < MAX_Y); // Checks if the position is within bounds
}

// Function to list the valid neighbors of a position
// Fills the `ns` array with up to `MAX_NEIGHBORS` neighbors of `p`
void list_neighbors(const struct position_t *p, struct position_t **ns)
{
  // Direction vectors for neighbors (8 possible directions)
  static const int dx[] = {1, -1, 0, 0, 1, -1, 1, -1};
  static const int dy[] = {0, 0, 1, -1, 1, -1, -1, 1};

  int count = 0;
  // Loop through each direction and calculate the new neighbor position
  for (int i = 0; i < MAX_NEIGHBORS; i++)
  {
    unsigned int nx = p->x + dx[i];                      // Calculate the new x-coordinate
    unsigned int ny = p->y + dy[i];                      // Calculate the new y-coordinate
    struct position_t *neighbor = make_position(nx, ny); // Create the neighbor position
    // Check if the neighbor is valid
    if (neighbor && is_valid_position(neighbor))
    {
      ns[count++] = neighbor; // Add valid neighbors to the list
    }
  }

  // Mark the remaining slots in `ns` as invalid
  for (int i = count; i < MAX_NEIGHBORS; i++)
  {
    ns[i] = make_invalid_position(); // Assign invalid positions to the remaining slots
  }
}
