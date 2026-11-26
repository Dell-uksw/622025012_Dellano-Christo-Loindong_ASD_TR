#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pet.h"

Hewan* loadHewan(int *jumlah, int *kapasitas, const char *file) {
    *jumlah = 0;
    *kapasitas = 10;
    Hewan *arr = (Hewan *)malloc(sizeof(Hewan) * (*kapasitas));
    FILE *fp = fopen(file, "r");
    if (!fp) return arr;

    Hewan h;
    while (fscanf(fp, "%d|%49[^|]|%49[^|]|%d|%d\n", &h.id, h.nama, h.jenis, &h.hari, &h.biaya) == 5) {
        tambahHewan(&arr, jumlah, kapasitas, h);
    }
    fclose(fp);
    return arr;
}

void saveHewan(Hewan *arr, int jumlah, const char *file) {
    FILE *fp = fopen(file, "w");
    if (!fp) return;
    for (int i = 0; i < jumlah; i++) {
        fprintf(fp, "%d|%s|%s|%d|%d\n", arr[i].id, arr[i].nama, arr[i].jenis, arr[i].hari, arr[i].biaya);
    }
    fclose(fp);
}

int tambahHewan(Hewan **arr, int *jumlah, int *kapasitas, Hewan baru) {
    for (int i = 0; i < *jumlah; i++) {
        if ((*arr)[i].id == baru.id) return 0;
    }
    if (*jumlah >= *kapasitas) {
        *kapasitas *= 2;
        *arr = (Hewan *)realloc(*arr, sizeof(Hewan) * (*kapasitas));
    }
    (*arr)[(*jumlah)++] = baru;
    return 1;
}

int hapusHewan(Hewan *arr, int *jumlah, int id, Hewan *terhapus) {
    for (int i = 0; i < *jumlah; i++) {
        if (arr[i].id == id) {
            if (terhapus) *terhapus = arr[i];
            for (int j = i; j < *jumlah - 1; j++) arr[j] = arr[j + 1];
            (*jumlah)--;
            return 1;
        }
    }
    return 0;
}

void tampilHewan(Hewan *arr, int jumlah) {
    if (jumlah == 0) { printf("[i] Data masih kosong.\n"); return; }
    printGaris();
    printf("%-5s | %-15s | %-10s | %-5s | %-10s\n", "ID", "Nama", "Jenis", "Hari", "Total");
    printGaris();
    for (int i = 0; i < jumlah; i++) {
        printf("%-5d | %-15s | %-10s | %-5d | Rp%-8d\n",
               arr[i].id, arr[i].nama, arr[i].jenis, arr[i].hari, arr[i].hari * arr[i].biaya);
    }
    printGaris();
}

void bubbleSortHari(Hewan *arr, int jumlah, int asc) {
    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = 0; j < jumlah - i - 1; j++) {
            if ((asc && arr[j].hari > arr[j + 1].hari) || (!asc && arr[j].hari < arr[j + 1].hari)) {
                Hewan tmp = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = tmp;
            }
        }
    }
}

void selectionSortBiaya(Hewan *arr, int jumlah, int asc) {
    for (int i = 0; i < jumlah - 1; i++) {
        int idx = i;
        for (int j = i + 1; j < jumlah; j++) {
            if ((asc && arr[j].biaya < arr[idx].biaya) || (!asc && arr[j].biaya > arr[idx].biaya)) idx = j;
        }
        Hewan tmp = arr[i]; arr[i] = arr[idx]; arr[idx] = tmp;
    }
}

void sequentialSearch(Hewan *arr, int jumlah, const char *kata) {
    int ketemu = 0;
    for (int i = 0; i < jumlah; i++) {
        if (strstr(arr[i].nama, kata) != NULL) {
            printf("-> [ID %d] %s (%s) - %d hari\n", arr[i].id, arr[i].nama, arr[i].jenis, arr[i].hari);
            ketemu = 1;
        }
    }
    if (!ketemu) printf("[i] Nama '%s' tidak ditemukan.\n", kata);
}

int binarySearchId(Hewan *arr, int jumlah, int targetId) {
    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = 0; j < jumlah - i - 1; j++) {
            if (arr[j].id > arr[j + 1].id) {
                Hewan tmp = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = tmp;
            }
        }
    }
    int l = 0, r = jumlah - 1;
    while (l <= r) {
        int m = (l + r) / 2;
        if (arr[m].id == targetId) return m;
        if (arr[m].id < targetId) l = m + 1;
        else r = m - 1;
    }
    return -1;
}