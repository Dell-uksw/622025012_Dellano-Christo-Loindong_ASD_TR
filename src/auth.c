#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "auth.h"

static unsigned int hashFunc(const char *str) {
    unsigned int hash = 0;
    while (*str) hash = (hash * 31) + (unsigned char)(*str++);
    return hash % HASH_SIZE;
}

void initHash(User *table[]) {
    for (int i = 0; i < HASH_SIZE; i++) table[i] = NULL;
}

static void insertHash(User *table[], const char *user, const char *pass) {
    unsigned int idx = hashFunc(user);
    User *node = (User *)malloc(sizeof(User));
    if (!node) return;
    strcpy(node->username, user);
    strcpy(node->password, pass);
    node->next = table[idx];
    table[idx] = node;
}

void loadAkun(User *table[], const char *file) {
    FILE *fp = fopen(file, "r");
    if (!fp) return;
    char u[MAX_STR], p[MAX_STR];
    while (fscanf(fp, "%49[^|]|%49[^\n]\n", u, p) == 2) {
        insertHash(table, u, p);
    }
    fclose(fp);
}

int registerAkun(User *table[], const char *user, const char *pass, const char *file) {
    for (int i = 0; i < HASH_SIZE; i++) {
        for (User *c = table[i]; c != NULL; c = c->next) {
            if (strcasecmp(c->username, user) == 0) return 0;
        }
    }
    FILE *fp = fopen(file, "a");
    if (!fp) return -1;
    fprintf(fp, "%s|%s\n", user, pass);
    fclose(fp);

    insertHash(table, user, pass);
    return 1;
}

int loginAkun(User *table[], const char *user, const char *pass) {
    unsigned int idx = hashFunc(user);
    for (User *c = table[idx]; c != NULL; c = c->next) {
        if (strcmp(c->username, user) == 0 && strcmp(c->password, pass) == 0) return 1;
    }
    return 0;
}

void freeHash(User *table[]) {
    for (int i = 0; i < HASH_SIZE; i++) {
        while (table[i]) {
            User *tmp = table[i];
            table[i] = table[i]->next;
            free(tmp);
        }
    }
}