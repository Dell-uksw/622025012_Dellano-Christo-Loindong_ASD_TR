#ifndef UTILS_H
#define UTILS_H

#define MAX_STR 50

void printGaris(void);
void bacaTeks(const char *prompt, char *buf, int size);
void bacaKredensial(const char *prompt, char *buf, int size);
int bacaAngka(const char *prompt, int min, int max);

#endif