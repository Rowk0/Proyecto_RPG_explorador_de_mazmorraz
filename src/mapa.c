#include "mapa.h"

/**
 * @brief Crea nodos vacios del mapa
 * 
 * @param n cantidad de nodos a crear
 * @return map mapa actualizado
 */
map create_map(int n) 
{
    if (n <= 0) return NULL;

    map new_map = malloc(sizeof(struct graph_map));
    if (new_map == NULL) return NULL;

    new_map->n = n;
    new_map->matrix = malloc(n * sizeof *new_map->matrix);

    for (int i = 0; i < n; i++)
    {
        new_map->matrix[i] = calloc(new_map->n, sizeof(int));
    }
    
    return new_map;
}

/**
 * @brief Añade las aristas desde from a to en el grafo mapa
 * 
 * Solo referenciando a los ids
 * 
 * @param m mapa al que actualizar
 * @param hab arreglo de habitaciones
 * @param from vertice donde comienza la arista
 * @param to vertice donde termina la arista
 * @return map devuelve el mapa actualizado
 */
map add_edges(map m, habitacion hab[], int from, int to)
{
    if(from < 0 || to < 0 || m == NULL || m->matrix == NULL) return NULL;

    int index_aux_from = id_to_index(hab, from);
    int index_aux_to = id_to_index(hab, to);

    if (index_aux_from == -1 || index_aux_to == -1)
    {
        printf("\nadd_edges: No se encontraron los id en el arreglo de habitaciones\n");
        return m;
    }
    

    m->matrix[index_aux_from][index_aux_to] = 1;
    m->matrix[index_aux_to][index_aux_from] = 1;

    return m;
}

/**
 * @brief Imprime el matriz de adyacencia del mapa
 * 
 * @param m mapa al que imprimir
 */
void print_map(map m, habitacion hab[])
{
    if (m == NULL || m->matrix == NULL) return;
    
    printf("\nMATRIZ DE ADYACENCIA DEL MAPA\n");
    printf("    ");

    //pimera fila
    for (int k = 0; k < m->n; k++)
    {
        printf("|%d", hab[k].id);
    }
    
    printf("|");
    printf("\n");

    for (int i = 0; i < m->n; i++)
    {
        printf("|%d|", hab[i].id);
        for (int j = 0; j < m->n; j++)
        {
            printf("  %d", m->matrix[i][j]);       
        }
        printf("\n");
    }
}

/**
 * @brief Convertidor de ids a indices de la matriz del mapa
 * 
 * @param hab arreglo de habitaciones
 * @param index indice del id que se quiere conocer
 * @return int devuelve el id
 */
int index_to_id(habitacion hab[], int index)
{
    return hab[index].id;
}

/**
 * @brief Se añade una habitacion al matriz de adyacencia
 * 
 * Se crea una matriz auxiliar con el tamaño nuevo de habitaciones/nodos, traspasando 
 * los nodos de la matriz de tamaño anterior y liberandola, para que finalmente el mapa
 * sea el mismo pero con tamaño diferente.
 * 
 * @param m mapa a actualizar
 * @param add cantidad de nodos a añadir
 * @return map devuelve el mapa actualizado
 */
map add_hab(map m, int add)
{

    if (m == NULL || add <= 0)
    {
        printf("Error: add_hab parametros introducidos");
        return m;
    }

    int n_aux = m->n + add;
    int **matrix_aux = malloc(n_aux * sizeof *matrix_aux);
    
    for (int i = 0; i < n_aux; i++)
    {
        matrix_aux[i] = calloc(n_aux, sizeof(int));
    }

    for (int j = 0; j < m->n; j++)
    {
        for (int k = 0; k < m->n; k++)
        {
            matrix_aux[j][k] = m->matrix[j][k];
        }
    }

    for (int x = 0; x < m->n; x++)
    {
        free(m->matrix[x]);
    }

    free(m->matrix);
    
    m->matrix = matrix_aux;
    m->n = n_aux;
    
    return m;
}

/**
 * @brief Se desconecta las conexiones pertenecientes al nodo del indice
 * 
 * @param m mapa al que actualizar
 * @param hab arreglo de habitaciones
 * @param id id del nodo que se quiere eliminar
 * @return map devuelve el mapa actualizado
 */
map remove_hab(map m, habitacion hab[], int id)
{
    if (m == NULL || id < 0 || id > MAX_ROOMS) 
    {
        printf("\nError: funcion remove_hab\n");
        return m;
    }

    int index_aux = id_to_index(hab, id);

    if (index_aux == -1)
    {
        printf("\nremove_hab: No se encontraron los id en el arreglo de habitaciones\n");
        return m;
    }

    for (int i = 0; i < m->n; i++)
    {
        m->matrix[index_aux][i] = -1;
        m->matrix[i][index_aux] = -1;
    }

    return m;
}

/**
 * @brief Convierte el id de las habitaciones en indice de la matriz del mapa
 * 
 * @param hab arreglo de habitaciones
 * @param id id del indice que se quiere buscar
 * @return int devuelve -1 si no se encuentra, caso contrario, devuelve el indice encontrado
 */
int id_to_index(habitacion hab[], int id)
{
    if (hab == NULL || id <= 0 || id > MAX_ROOMS)
    {
        printf("Error: id_to_index");
        return -1;
    }
    
    for (int i = 0; i < MAX_ROOMS; i++)
    {
        if (hab[i].id == id) return i;
    }

    printf("\nNo se encontró el indice\n");
    return -1;
}