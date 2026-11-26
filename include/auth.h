#ifndef AUTH_H
#define AUTH_H

#include "utils.h"

#define HASH_SIZE 31

typedef struct User {
    char username[MAX_STR];
    char password[MAX_STR];
    struct User *next;
} User;

void initHash(User *table[]);
void loadAkun(User *table[], const char *file);
int registerAkun(User *table[], const char *user, const char *pass, const char *file);
int loginAkun(User *table[], const char *user, const char *pass);
void freeHash(User *table[]);

#endif