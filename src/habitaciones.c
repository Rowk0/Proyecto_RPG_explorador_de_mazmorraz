#include "habitaciones.h"

room* create_room(int id, char *name, char* desc, char* type, char* treasure, char* hidden, char* enemy){
    room *new;

    // VÁLIDACIONES

    if(id < 0){
        printf("Error: ID inválido\n");
        return NULL;
    }
    
    if (name == NULL || desc == NULL || type == NULL || treasure == NULL || enemy == NULL || hidden == NULL) {
        printf("Error: Campo faltante\n");
        return NULL;
    }

    if (name[0] == '\0' || desc[0] == '\0' ||
        treasure[0] == '\0' || enemy[0] == '\0') {
        printf("Error: Hay un campo vacío\n");
        return NULL;
    }

    if(is_valid_type(type) == 0){
        printf("Error: Tipo de habitación no es válido\n");
        return NULL;
    }

    if(strcmp(type, "COMBATE") == 0 && strcmp(enemy, "-") != 0){
        printf("Error: Para una habitación de combate exista debe tener un enemigo dentro\n");
        return NULL;
    }

    if(strcmp(type, "TESORO") == 0 && strcmp(type, "-") != 0){
        printf("Error: Para que exista una habitación de tipo tesoro, debe tener un tesoro adentro\n");
        return NULL;
    }

    new = calloc(1, sizeof(room));
    if(new == NULL){
        printf("Error: No se pudo asignar memoria a la habitación\n");
        return NULL;
    }

    new->id = id;
    //falta hidden
    new->name = copy_text(name);
    new->desc = copy_text(desc);
    new->type = copy_text(type);
    new->treasure = copy_text(treasure);
    new->enemy = copy_text(enemy);

    if (new->name == NULL || new->desc == NULL || new->type == NULL ||
        new->treasure == NULL || new->enemy == NULL) {
        printf("Error: No se pudo asignar memoria a los datos\n");
        free_room(new);
        return NULL;
    }

    return new;    
}
    

/**
 * @brief Verifica si el tipo de habitación es válido.
 * 
 * @param type 
 * @return int Retorna 1 si el tipo de habitación es válido o returna 0 si no es válido.
 */
int is_valid_type(char* type){
    int i = 0;

    char *valid_types[] = {"COMBATE", "INICIO", "VACIA", "TESORO", "JEFE"};
    for(i = 0; i < 5; i++){
        if(strcmp(valid_types[i], type) == 0){
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Libera la memoria de una habitación
 * 
 * @param r 
 */
void free_room(room *r){
    if (r == NULL){
        printf("Error: Habitación es NULL\n");
        return;
    }

    free(r->name);
    free(r->desc);
    free(r->type);
    free(r->treasure);
    free(r);

    return;
}

/**
 * @brief Función para copiar texto
 * 
 * @param text 
 * @return char* Retorna un puntero 
 */
char *copy_text(char *text)
{
    char *copy = malloc(strlen(text) + 1);
 
    if (copy != NULL) {
        strcpy(copy, text);
    }
    return copy;
}
 