#include <stdio.h>
#include <stdlib.h>
#include "position.h"

// Déclaration d'un tableau global contenant des positions aléatoires
struct position_t random_positions[MAX_POSITIONS];

// Fonction pour initialiser les positions avec des valeurs aléatoires
// `seed` est utilisé pour initialiser le générateur de nombres aléatoires
void init_positions(struct position_t random_positions[], unsigned int seed)
{

  for (int i = 0; i < MAX_POSITIONS; i++)
  {
    random_positions[i].x = rand() % MAX_X; // Génère une abscisse aléatoire
    random_positions[i].y = rand() % MAX_Y; // Génère une ordonnée aléatoire
  }
}

// Tableau global de positions, utilisé pour stocker des positions valides
struct position_t positions[MAX_POSITIONS];

// Index pour savoir quelle position est actuellement libre dans le tableau
unsigned int position_index = 0;

// Fonction pour créer une position à partir de ses coordonnées (x, y)
// Si l'espace est disponible, elle la stocke dans `positions` et retourne l'adresse de la position
// Si l'espace est plein, elle retourne NULL
struct position_t *make_position(unsigned int x, unsigned int y)
{
  if (position_index < MAX_POSITIONS)
  {
    positions[position_index].x = x;     // Assigne la valeur de x à la position
    positions[position_index].y = y;     // Assigne la valeur de y à la position
    return &positions[position_index++]; // Retourne l'adresse de la position et incrémente l'index
  }
  return NULL; // Retourne NULL si le tableau est plein
}

// Fonction pour créer une position invalide
// Cette fonction retourne une position qui dépasse les limites des coordonnées valides
struct position_t *make_invalid_position()
{
  static struct position_t p;  // Déclaration statique pour que la position persiste
  p.x = rand() % (MAX_X + 10); // Déclaration statique pour que la position persiste
  p.y = rand() % (MAX_X + 10); // Génère une ordonnée invalide
  return &p;                   // Retourne l'adresse de la position invalide
}

// Accesseur pour récupérer la valeur de l'abscisse (x) d'une position
// Si la position est NULL, elle retourne 0
unsigned int position_x(const struct position_t *p)
{
  if (p != NULL)                 // Vérifie si le pointeur est valide
    return (unsigned int)(p->x); // Retourne la valeur de l'abscisse
  return 0;                      // Retourne 0 si le pointeur est NULL
}

// Accesseur pour récupérer la valeur de l'ordonnée (y) d'une position
// Si la position est NULL, elle retourne 0
unsigned int position_y(const struct position_t *p)
{
  if (p != NULL)                 // Vérifie si le pointeur est valide
    return (unsigned int)(p->y); // Retourne la valeur de l'ordonnée
  return 0;                      // Retourne 0 si le pointeur est NULL
}

// Fonction pour convertir une position en chaîne de caractères
// Remplie le buffer `buf` avec une représentation textuelle de la position
void position_to_string(const struct position_t *p, char *buf)
{
  if (p != NULL && buf != NULL)
  {                                                         // Vérifie que les pointeurs ne sont pas NULL
    snprintf(buf, MAX_POS_STR - 1, "(%u, %u)", p->x, p->y); // Formate la position sous forme de chaîne
  }
}

// Fonction pour vérifier si une position est valide
// Une position est valide si elle se trouve dans les limites définies par MAX_X et MAX_Y
int is_valid_position(const struct position_t *p)
{
  return (p != NULL && p->x < MAX_X && p->y < MAX_Y); // Vérifie si la position est dans les limites
}

// Fonction pour lister les voisins valides d'une position
// Remplie le tableau `ns` avec jusqu'à `MAX_NEIGHBORS` voisins de `p`
void list_neighbors(const struct position_t *p, struct position_t **ns)
{
  // Tableau des voisins potentiels (coordonnées adjacentes)
  struct position_t *neighbors[] = {
      make_position(p->x + 1, p->y),     // Voisin à droite
      make_position(p->x - 1, p->y),     // Voisin à gauche
      make_position(p->x, p->y + 1),     // Voisin en haut
      make_position(p->x, p->y - 1),     // Voisin en bas
      make_position(p->x + 1, p->y + 1), // Voisin en diagonale (haut droite)
      make_position(p->x - 1, p->y - 1), // Voisin en diagonale (bas gauche)
      make_position(p->x - 1, p->y + 1), // Voisin en diagonale (haut gauche)
      make_position(p->x + 1, p->y - 1)  // Voisin en diagonale (bas droite)
  };

  int count = 0; // Compteur pour les voisins valides
  // Vérifie chaque voisin potentiel et ajoute ceux qui sont valides
  for (int i = 0; i < MAX_NEIGHBORS; i++)
  {
    
    if (neighbors[i] != NULL && is_valid_position(neighbors[i]))
    {                           // Si voisin valide
      ns[count] = neighbors[i]; // Ajoute le voisin dans le tableau `ns`
      count++;                  // Incrémente le compteur
      if (is_valid_position(neighbors[i]))
      {
        ns[count] = neighbors[i];
        count++;
      }
    }
  }
}
