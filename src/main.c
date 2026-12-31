#include <stdio.h>
#include "mapa.h"
#include "habitaciones.h"
#include "queue.h"

int main()
{
    map map;
    room arr_habs[MAX_ROOMS]; //Guardar aquí la informacion que se saque al cargar mazmorra.txt

    //habitaciones de test
    arr_habs[0].id = 35;
    arr_habs[1].id = 80;
    arr_habs[2].id = 60;
    arr_habs[3].id = 90;
    arr_habs[4].id = 120;
    arr_habs[5].id = 150;
    arr_habs[6].id = 999; //nodo aislado

    //PROBANDO GRAFO
    map = create_map(7);
    add_edges(map, arr_habs, 35, 80);
    add_edges(map, arr_habs, 35, 60);
    add_edges(map, arr_habs, 80, 90);
    add_edges(map, arr_habs, 80, 120);
    add_edges(map, arr_habs, 60, 120);
    add_edges(map, arr_habs, 90, 150);
    print_map(map, arr_habs);
    map_bfs(map, arr_habs, 35);
    map_dfs(map, arr_habs, 35);
    rooms_to_k_hallways(map, arr_habs, 35, 3);

    return 0;
}