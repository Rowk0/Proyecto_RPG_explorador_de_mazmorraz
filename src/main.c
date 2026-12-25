#include <stdio.h>
#include "mapa.h"
#include "habitaciones.h"

int main()
{
    map map;
    habitacion arr_habs[MAX_ROOMS];

    arr_habs[0].id = 35;
    arr_habs[1].id = 80;

    map = create_map(3); 
    add_edges(map, 0, 1);
    print_map(map);
    remove_hab(map, 1);
    print_map(map);

    return 0;
}