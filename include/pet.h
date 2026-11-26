#ifndef PET_H
#define PET_H

#include "utils.h"

typedef struct {
    int id;
    char nama[MAX_STR];
    char jenis[MAX_STR];
    int hari;
    int biaya;
} Hewan;

/* Array Dinamis & File I/O */
Hewan* loadHewan(int *jumlah, int *kapasitas, const char *file);
void saveHewan(Hewan *arr, int jumlah, const char *file);
int tambahHewan(Hewan **arr, int *jumlah, int *kapasitas, Hewan baru);
int hapusHewan(Hewan *arr, int *jumlah, int id, Hewan *terhapus);
void tampilHewan(Hewan *arr, int jumlah);

/* Sorting & Searching */
void bubbleSortHari(Hewan *arr, int jumlah, int asc);
void selectionSortBiaya(Hewan *arr, int jumlah, int asc);
void sequentialSearch(Hewan *arr, int jumlah, const char *kata);
int binarySearchId(Hewan *arr, int jumlah, int targetId);

#endif