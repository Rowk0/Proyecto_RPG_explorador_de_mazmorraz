#ifndef HABITACIONES_H
#define HABITACIONES_H

#define MAX_NEIGHBOORS 20
#define MAX_ROOMS 50

typedef struct 
{
    int id;
    char *nombre;
    char *descripcion;
    char *tipo;
    char *tesoro;
    char *enemigo;
    char oculta;
    int vecinas[MAX_NEIGHBOORS];
} habitacion;

#endif