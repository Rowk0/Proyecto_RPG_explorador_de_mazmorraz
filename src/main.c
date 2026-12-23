#include <stdio.h>
#include "mapa.h"

int main()
{
    map map;

    map = create_map(10);

    printf("%d", map->matrix);

    return 0;
}