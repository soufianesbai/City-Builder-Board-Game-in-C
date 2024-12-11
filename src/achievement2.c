#include <stdio.h>
#include <stdbool.h>
#include<time.h>
#include"board.h"
#define X 5  // taille du plateau (exemple de 5x5)
#define Y 5  // taille du plateau (exemple de 5x5)

static int grid[X][Y];  // plateau de jeu
static bool visited[X][Y];  // pour marquer les mines déjà visitées

// Directions possibles (haut, bas, gauche, droite)
static int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

// Fonction DFS pour parcourir une composante connexe
void dfs(int x, int y, int *size) {
    visited[x][y] = true;
    (*size)++;

    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i][0];
        int ny = y + directions[i][1];
        
        if (nx >= 0 && ny >= 0 && nx < X && ny < Y&& grid[nx][ny] == 1 && !visited[nx][ny]) {
            dfs(nx, ny, size);
        }
    }
}

// Fonction pour calculer le coût total de la répartition
int calculate_cost() {
    int cost = 0;

    for (int i = 0; i < X; i++) {
        for (int j = 0; j < Y; j++) {
            if (grid[i][j] == 1 && !visited[i][j]) {
                int size = 0;
                dfs(i, j, &size);
                cost += size * size;  // Ajoute le carré de la taille de la composante
            }
        }
    }

    return cost;
}


// Initialisation aléatoire des ressources
void initialize_random_resources(board_t *board, int num_resources) {
    srand(time(NULL));

    for (int i = 0; i < num_resources; i++) {
        int x, y;
        do {
            x = rand() % X;
            y = rand() % Y;
        } while (board->grid[x][y].type == MINE);

        board->grid[x][y].type = MINE;
    }
}

// Perturber légèrement le placement
void perturb_placement(board_t *board) {
    for (int i = 0; i < 3; i++) {  // Perturbe jusqu'à 3 mines
        int x, y;
        do {
            x = rand() % MAX_X;
            y = rand() % MAX_Y;
        } while (board->grid[x][y].type != MINE);

        board->grid[x][y].type = EMPTY;

        int new_x, new_y;
        do {
            new_x = rand() % X;
            new_y = rand() % Y;
        } while (board->grid[new_x][new_y].type == MINE);

        board->grid[new_x][new_y].type = MINE;
    }
}

// Recherche d'un placement optimal
void find_optimal_placement(board_t *board, int num_resources, int max_iterations) {
    int best_cost = INT_MAX;
    board_t best_board;

    for (int i = 0; i < max_iterations; i++) {
        board_t temp_board = *board;

        initialize_random_resources(&temp_board, num_resources);
        int current_cost = calculate_cost(&temp_board);

        if (current_cost < best_cost) {
            best_cost = current_cost;
            best_board = temp_board;
        } else {
            perturb_placement(&temp_board);
        }
    }

    *board = best_board;
    printf("Meilleur coût trouvé : %d\n", best_cost);
}


int main() {
    // Exemple de plateau avec des mines (1 = mine, 0 = vide)
    int example_grid[5][5] = {
        {1, 0, 1, 0, 0},
        {1, 1, 0, 0, 1},
        {0, 0, 1, 1, 0},
        {0, 1, 1, 0, 0},
        {1, 0, 0, 0, 1}
    };

    // Copier l'exemple de plateau dans notre grille globale
    for (int i = 0; i < X ; i++) {
        for (int j = 0; j < Y; j++) {
            grid[i][j] = example_grid[i][j];
        }
    }

    // Initialiser la grille de visites
    for (int i = 0; i < X; i++) {
        for (int j = 0; j < Y; j++) {
            visited[i][j] = false;
        }
    }

    int total_cost = calculate_cost();
    printf("Le coût de la répartition des mines est: %d\n", total_cost);
    board_t board = {{{EMPTY}}};

    int num_resources = 10;
    find_optimal_placement(&board, num_resources, 100);

    printf("Plateau optimisé :\n");
    for (int y = 0; y < Y; y++) {
        for (int x = 0; x < X; x++) {
            printf("%c ", board.grid[x][y].type == MINE ? 'M' : '.');
        }
        printf("\n");
    }
    return 0;
}
