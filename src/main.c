#include <stdio.h>
#include "mapa.h"
#include "habitaciones.h"

int main()
{
    map map;
    habitacion arr_habs[MAX_ROOMS]; //Guardar aquí la informacion que se saque al cargar mazmorra.txt

    //habitaciones de test
    arr_habs[0].id = 35;
    arr_habs[1].id = 80;
    arr_habs[2].id = 60;
    arr_habs[3].id = 90;

    map = create_map(3); 
    add_edges(map, arr_habs, 35, 80);
    add_edges(map, arr_habs, 35, 60);
    print_map(map, arr_habs);
    add_hab(map, 1);
    add_edges(map, arr_habs, 35, 90);
    print_map(map, arr_habs);
    print_neighbours(map, arr_habs, 35);
    //remove_hab(map, 1);
    //print_map(map, arr_habs);
    //remove_edges(map, arr_habs, 35, 80);
    //print_map(map, arr_habs);

    return 0;
}