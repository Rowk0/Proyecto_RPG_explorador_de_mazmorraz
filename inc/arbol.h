#ifndef ARBOLES_H
#define ARBOLES_H

#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include "habitaciones.h"

typedef struct Node* PtrToNode;
typedef PtrToNode SearchTree;
typedef PtrToNode Position;

struct Node {
room room;
Position left;
Position right;
};

SearchTree abb_insert(room r, SearchTree t);
SearchTree abb_find_id(int id, SearchTree t);
SearchTree abb_find_min(SearchTree t);
SearchTree abb_find_max(SearchTree t);
void abb_print_inorder(SearchTree t);
void abb_print_preorder(SearchTree t);
void abb_print_postorder(SearchTree t);
int abb_position_get_id(Position p);

#endif