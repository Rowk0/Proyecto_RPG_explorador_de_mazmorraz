#include <stdio.h>
#include "mapa.h"

int main()
{
    map map;

    map = create_map(10); //Se crean 3 nodos vacios
    add_edges(map, 1, 2);
    print_map(map);

    return 0;
}