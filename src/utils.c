#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "utils.h"

void printGaris(void) {
    printf("==========================================================\n");
}

void bacaTeks(const char *prompt, char *buf, int size) {
    while (1) {
        printf("%s", prompt);
        if (fgets(buf, size, stdin)) {
            buf[strcspn(buf, "\r\n")] = '\0';
            int adaHuruf = 0;
            for (int i = 0; buf[i] != '\0'; i++) {
                if (!isspace((unsigned char)buf[i])) {
                    adaHuruf = 1;
                    break;
                }
            }
            if (adaHuruf && strchr(buf, '|') == NULL) return;
        }
        printf("[!] Input tidak boleh kosong/spasi saja atau berisi '|'.\n");
    }
}

void bacaKredensial(const char *prompt, char *buf, int size) {
    while (1) {
        printf("%s", prompt);
        if (fgets(buf, size, stdin)) {
            buf[strcspn(buf, "\r\n")] = '\0';
            int len = (int)strlen(buf);
            int valid = (len >= 3);
            for (int i = 0; i < len; i++) {
                if (!isalnum((unsigned char)buf[i])) {
                    valid = 0;
                    break;
                }
            }
            if (valid) return;
        }
        printf("[!] Minimal 3 karakter dan hanya boleh huruf atau angka (tanpa spasi/simbol).\n");
    }
}

int bacaAngka(const char *prompt, int min, int max) {
    char line[64], *end;
    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin)) {
            line[strcspn(line, "\r\n")] = '\0';
            if (line[0] != '\0' && !isspace((unsigned char)line[0])) {
                long val = strtol(line, &end, 10);
                if (*end == '\0' && val >= min && val <= max) {
                    return (int)val;
                }
            }
        }
        printf("[!] Input tidak valid. Masukkan angka (%d - %d).\n", min, max);
    }
}