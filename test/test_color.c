#include <stdio.h>
#include "../src/color.h"

int main()
{
    for (enum color_t c = BLACK; c <= SHINY; c++)
    {
        printf("%sTesting color %s%s\n", color_start(c), color_to_string(c), color_stop());
    }

    printf("This text should be in the default color %s\n", color_stop());

    printf("Testing unknown color: %s\n", color_to_string(MAX_COLORS + 1));

    return 0;
}
