#ifndef BST_H
#define BST_H

#include "pet.h"

typedef struct BST {
    Hewan data;
    struct BST *left, *right;
} BST;

BST* insertBST(BST *root, Hewan h);
BST* searchBST(BST *root, int id);
BST* deleteBST(BST *root, int id);
void traversalBST(BST *root, int mode); /* 1=In, 2=Pre, 3=Post */
void freeBST(BST *root);

#endif