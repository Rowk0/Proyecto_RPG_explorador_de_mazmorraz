#ifndef HABITACIONES_H
#define HABITACIONES_H

#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#define MAX_NEIGHBOORS 20
#define MAX_ROOMS 99

typedef struct 
{
    int id;
    char *name;
    char *desc;
    char *type;
    char *treasure;
    char *enemy;
    char *hidden;
    int neighbor[MAX_NEIGHBOORS];
} room;


void free_room(room *r);
char *copy_text(char *text);
room* create_room(int id, char *name, char* desc, char* type, char* treasure, char* hidden, char* enemy);
int is_valid_type(char* type);

#endif