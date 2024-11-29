#include <stdio.h>

#include "../src/resource.h"

int main()
{
    // Définition de deux tableaux de ressources pour les tests
    unsigned int r1[NUM_RESOURCES] = {10, 20, 30, 40, 50, 60};
    unsigned int r2[NUM_RESOURCES] = {5, 10, 15, 20, 25, 30};
    unsigned int res[NUM_RESOURCES] = {0};

    // Test de resource_to_string et resource_to_short_string
    for (enum resource_t r = NOTHING; r <= EMERALD; r++)
    {
        printf("Resource: %s (%s)\n", resource_to_string(r), resource_to_short_string(r));
    }

    // Test de resource_color_start et resource_color_stop
    for (enum resource_t r = NOTHING; r <= EMERALD; r++)
    {
        printf("%sResource: %s%s\n", resource_color_start(r), resource_to_short_string(r), resource_color_stop());
    }

    // Test de resource_le_than
    int result = resource_le_than(r1, r2);
    printf("Les ressources de r1 sont-elles inférieures à celles de r2? %s\n", result ? "Oui" : "Non");

    // Test de resource_add
    resource_add(r1, r2, res);
    printf("Résultat de r1 + r2: ");
    for (int i = 0; i < NUM_RESOURCES; i++)
    {
        printf("%u ", res[i]);
    }
    printf("\n");

    // Test de resource_sub
    printf("Résultat de r1 - r2: ");
    resource_sub(r1, r2, res);
    for (int i = 0; i < NUM_RESOURCES; i++)
    {
        printf("%u ", res[i]);
    }
    printf("\n");

    return 0;
}