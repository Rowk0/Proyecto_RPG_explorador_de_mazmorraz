#include "arbol.h"


/**
 * @brief Inserta una habitación en el ABB, según su id.
 * 
 * Una id menor que el nodo actual se inserta a la izquierda y
 * un id mayor a la derecha. EL árbol pasa a ser el dueño.
 * @param r Habitación a insertar
 * @param t ABB donde se debe insertar la habitación
 * @return SearchTree Referencia al ABB con la habitación insertada.
 */
SearchTree abb_insert(room r, SearchTree t){

    if(t == NULL){
        t = malloc(sizeof(struct Node));
        if(t == NULL){
            printf("Error: No se pudo asignar memoria para crear el árbol\n");
            return t;
        }
        t->room = r;
        t->left = NULL;
        t->right = NULL;
        return t;
    }
    
    if(r.id == t->room.id){
        printf("Error: Id coincide con uno existente.\n");
        return t;
    }

    if(r.id < t->room.id){
        t->left = abb_insert(r, t->left);
    }

    if(r.id > t->room.id){
        t->right = abb_insert(r, t->right);
    }

    return t;
}

/**
 * @brief 
 * 
 * @param id 
 * @param t 
 * @return SearchTree 
 */
SearchTree abb_find_id(int id, SearchTree t){
    if(t == NULL){
        printf("Error:El árbol esta vacío\n");
        return t;
    }

    if(id == abb_position_get_id(t))
        return t;
    else if(id < abb_position_get_id(t))
        return abb_find_id(id, t->left);
    else
        return abb_find_id(id, t->right);
}

SearchTree abb_find_min(SearchTree t){
    if (t == NULL){
        printf("Error: Árbol vacío.\n");
        return NULL;
    }
    while(t->left != NULL)
        t = t->left;
    return t;
}

SearchTree abb_find_max(SearchTree t){
    if (t == NULL){
        printf("Error: Árbol vacío.\n");
        return NULL;
    }
    while(t->right != NULL)
        t = t->right;
    return t;
}


void abb_print_inorder(SearchTree t){
    if (t == NULL) return;

    abb_print_inorder(t->left);
    printf("%d|%s\n",t->room.id,t->room.name);
    abb_print_inorder(t->right);

    return;
}

void abb_print_preorder(SearchTree t){
    if(t == NULL) return;

    printf("%d|%s\n",t->room.id,t->room.name);
    abb_print_inorder(t->left);
    abb_print_inorder(t->right);

    return;
}

void abb_print_postorder(SearchTree t){
    if(t == NULL) return;

    abb_print_inorder(t->left);
    abb_print_inorder(t->right);
    printf("%d|%s\n",t->room.id,t->room.name);

    return;
}

/**
 * @brief 
 * 
 * @param p 
 * @return int 
 */
int abb_position_get_id(Position p){
    if(p == NULL){
        printf("Error: Posicion vacía\n");
        return -1;
    }

    return p->room.id;
}

