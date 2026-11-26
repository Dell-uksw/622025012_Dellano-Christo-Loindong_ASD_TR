#include <stdio.h>
#include <stdlib.h>
#include "bst.h"

BST* insertBST(BST *root, Hewan h) {
    if (!root) {
        BST *n = (BST *)malloc(sizeof(BST));
        n->data = h; n->left = n->right = NULL;
        return n;
    }
    if (h.id < root->data.id) root->left = insertBST(root->left, h);
    else if (h.id > root->data.id) root->right = insertBST(root->right, h);
    return root;
}

BST* searchBST(BST *root, int id) {
    if (!root || root->data.id == id) return root;
    return id < root->data.id ? searchBST(root->left, id) : searchBST(root->right, id);
}

BST* deleteBST(BST *root, int id) {
    if (!root) return NULL;
    if (id < root->data.id) root->left = deleteBST(root->left, id);
    else if (id > root->data.id) root->right = deleteBST(root->right, id);
    else {
        if (!root->left) { BST *t = root->right; free(root); return t; }
        if (!root->right) { BST *t = root->left; free(root); return t; }
        BST *succ = root->right;
        while (succ->left) succ = succ->left;
        root->data = succ->data;
        root->right = deleteBST(root->right, succ->data.id);
    }
    return root;
}

void traversalBST(BST *root, int mode) {
    if (!root) return;
    if (mode == 2) printf("ID %-4d | %s (%s)\n", root->data.id, root->data.nama, root->data.jenis);
    traversalBST(root->left, mode);
    if (mode == 1) printf("ID %-4d | %s (%s)\n", root->data.id, root->data.nama, root->data.jenis);
    traversalBST(root->right, mode);
    if (mode == 3) printf("ID %-4d | %s (%s)\n", root->data.id, root->data.nama, root->data.jenis);
}

void freeBST(BST *root) {
    if (!root) return;
    freeBST(root->left); freeBST(root->right); free(root);
}