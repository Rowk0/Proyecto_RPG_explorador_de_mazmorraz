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
 * @param m mapa al que actualizar
 * @param hab arreglo de habitaciones
 * @param id_from vertice donde comienza la arista
 * @param id_to vertice donde termina la arista
 * @return map devuelve el mapa actualizado
 */
map add_edges(map m, room hab[], int id_from, int id_to)
{
    if(id_from < 0 || id_to < 0 || m == NULL || m->matrix == NULL || hab == NULL)
    {
        printf("\nError: add_edges parametros invalidos\n");
        return NULL;
    } 

    int index_aux_from = id_to_index(hab, id_from);
    int index_aux_to = id_to_index(hab, id_to);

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
 * @brief Elimina las aristas desde from a to en el grafo mapa
 * 
 * @param m mapa al que actualizar
 * @param hab arreglo de habitaciones
 * @param id_from vertice donde comienza la arista
 * @param id_to vertice donde termina la arista
 * @return map devuelve el mapa actualizado
 */
map remove_edges(map m, room hab[], int id_from, int id_to)
{
    if(id_from < 0 || id_to < 0 || m == NULL || m->matrix == NULL || hab == NULL) return NULL;

    int index_aux_from = id_to_index(hab, id_from);
    int index_aux_to = id_to_index(hab, id_to);

    if (index_aux_from == -1 || index_aux_to == -1)
    {
        printf("\nadd_edges: No se encontraron los id en el arreglo de habitaciones\n");
        return m;
    }
    
    m->matrix[index_aux_from][index_aux_to] = 0;
    m->matrix[index_aux_to][index_aux_from] = 0;

    return m;
}

/**
 * @brief Imprime el matriz de adyacencia del mapa
 * 
 * @param m mapa al que imprimir
 * @param hab arreglo de habitaciones
 */
void print_map(map m, room hab[])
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
 * @brief Imprime los nodos vecinos del nodo introducido
 * 
 * @param m grafo mapa del nodo
 * @param id_node id del nodo principal a buscar sus vecinos
 */
void print_neighbours(map m, room hab[], int id_node)
{
    if (m == NULL) return;

    printf("\nVECINOS DE %d - ", id_node);

    for (int i = 0; i < m->n; i++)
    {
        if (m->matrix[i][id_to_index(hab, id_node)] == 1)
        {
            printf("%d ", index_to_id(hab, i));
        }
    }

    printf("\n");
}

/**
 * @brief Recorre el grafo por anchura desde el vertice origen e imprime
 * los vertices a medida que los visita
 * 
 * @param m mapa a recorrer
 * @param hab arreglo de habitaciones
 * @param origin_id id del nodo origen de donde parte el algoritmo
 */
void map_bfs(map m, room hab[], int origin_id)
{
    if (m == NULL || origin_id <= 0 || hab == NULL)
    {
        printf("Error: map_bfs parametros nulos");
        return;
    }
    
    queue bfs_queue;
    int visited[m->n];
    int actual_node_index = id_to_index(hab, origin_id);
    int index;

    if (actual_node_index == -1)
    {
        printf("\nError: map_bfs no se encotró el id en las habitaciones\n");
        return;
    }

    bfs_queue = queue_create(m->n);
    bfs_queue = queue_enqueue(actual_node_index, bfs_queue);

    for (int i = 0; i < m->n; i++)
    {
        visited[i] = 0;
    }
    
    visited[actual_node_index] = 1;

    printf("\nBFS MAPA DESDE EL NODO %d: ", origin_id);

    while (bfs_queue->size != 0)
    {
        index = queue_dequeue(bfs_queue);

        printf("%d ", index_to_id(hab, index));

        for (int i = 0; i < m->n; i++)
        {
            if (m->matrix[index][i] == 1 && visited[i] == 0)
            {
                bfs_queue = queue_enqueue(i, bfs_queue);
                visited[i] = 1;
            }
        }
    }

    printf("\n");

    queue_free(bfs_queue);

    return;
}

/**
 * @brief Recorre el grafo por profundidad desde el vertice de origen e imprime
 * los vertices a medida que los visita
 * 
 * @param m mapa a recorrer
 * @param hab arreglo de habitaciones
 * @param origin_id id del nodo origen de donde parte el algoritmo
 */
void map_dfs(map m, room hab[], int origin_id)
{
    if (m == NULL || hab == NULL || id_to_index(hab, origin_id) >= m->n)
    {
        printf("\nError: map_defs parametros nulos\n");
        return;
    }

    int actual_node_index = id_to_index(hab, origin_id);
    int visited[m->n];

    for (int i = 0; i < m->n; i++)
    {
        visited[i] = 0;
    }

    printf("\nDFS MAPA DESDE EL NODO %d: ", origin_id);

    map_dfs_rec(m, hab, actual_node_index, visited);

    return;
}

/**
 * @brief Funcion auxiliar para la version recursiva del algoritmo DFS
 * 
 * Como el arreglo visited siempre se va actualizando entre llamadas
 * sirve como caso limite
 * 
 * @param m mapa a recorrer
 * @param hab arreglo de habitaciones
 * @param index indice del nodo actual en donde se encuentra el algoritmo
 * @param visited arreglo de nodos visitados para evitar ciclos
 */
void map_dfs_rec(map m, room hab[], int index, int visited[])
{ 
    visited[index] = 1;
    printf("%d ", hab[index].id);

    for (int i = 0; i < m->n; i++)
    {
        if (m->matrix[index][i] == 1 && visited[i] == 0)
        {
            map_dfs_rec(m, hab, i, visited);
        }    
    }

    return;
}

/**
 * @brief Imprime las id de las habitaciones que se encuentran a k pasillos
 * de distancia del nodo origen
 * 
 * Es una variacion del argoritmo bfs solo que acotamos su busqueda por pasillos
 * e intercambiamos la variable visited por dist que representa la distancia de los pasillos
 * asignando el mismo valor + 1 entre llamadas
 * 
 * @param m mapa a recorrer
 * @param hab arreglo de habitaciones
 * @param origin_id id del nodo origen
 * @param k distancia de pasillos 
 */
void rooms_to_k_hallways(map m, room hab[], int origin_id, int k)
{
    if (m == NULL || hab == NULL || k <= 0)
    {
        printf("\nError: rooms_to_k_hallways parametros nulos\n");
        return;
    }
    
    queue queue;
    int actual_node_index = id_to_index(hab, origin_id);
    int dist[m->n];
    int index;
    
    for (int i = 0; i < m->n; i++)
    {
        dist[i] = -1;
    }

    queue = queue_create(m->n);
    queue = queue_enqueue(actual_node_index, queue);
    dist[actual_node_index] = 0;

    printf("\nHABITACIONES A %d pasillos de %d: ", k, origin_id);

    while (queue->size != 0) 
    {
        index = queue_dequeue(queue);

        if (actual_node_index != index)
        {
            printf("%d ", hab[index].id);
        }
        
        if (dist[index] == k) continue;

        for (int i = 0; i < m->n; i++)
        {
            if (m->matrix[index][i] == 1 && dist[i] == -1)
            {
                dist[i] = dist[index] + 1;
                queue = queue_enqueue(i , queue);
            }
        }
    }   

    queue_free(queue);
    
    printf("\n");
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
 * @brief Se elimina una habitacion al matriz de adyacencia
 * 
 * Se crea una matriz auxiliar con el tamaño nuevo de habitaciones/nodos, traspasando 
 * los nodos de la matriz de tamaño anterior y liberandola, para que finalmente el mapa
 * sea el mismo pero con tamaño diferente.
 * 
 * @param m mapa al que actualizar
 * @param remove cantidad de nodos a eliminar
 * @return map devuelve el mapa actualizado
 */
map remove_hab(map m, int remove)
{
    if (m == NULL || remove<= 0)
    {
        printf("Error: remove_hab parametros introducidos");
        return m;
    }

    int n_aux = m->n - remove;
    int **matrix_aux = malloc(n_aux * sizeof *matrix_aux);
    
    for (int i = 0; i < n_aux; i++)
    {
        matrix_aux[i] = calloc(n_aux, sizeof(int));
    }

    for (int j = 0; j < n_aux; j++)
    {
        for (int k = 0; k < n_aux; k++)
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
 * @brief Convierte el id de las habitaciones en indice de la matriz del mapa
 * 
 * @param hab arreglo de habitaciones
 * @param id id del indice que se quiere buscar
 * @return int devuelve -1 si no se encuentra, caso contrario, devuelve el indice encontrado
 */
int id_to_index(room hab[], int id)
{
    if (hab == NULL || id <= 0)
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

/**
 * @brief Convertidor de ids a indices de la matriz del mapa
 * 
 * @param hab arreglo de habitaciones
 * @param index indice del id que se quiere conocer
 * @return int devuelve el id
 */
int index_to_id(room hab[], int index)
{
    return hab[index].id;
}