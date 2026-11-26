#ifndef SERVICE_H
#define SERVICE_H

#include "pet.h"

typedef struct NodeAksi {
    int tipe; /* 1 = Tambah, 2 = Hapus */
    Hewan data;
    struct NodeAksi *next;
} NodeAksi;

/* Queue (Antrean Grooming) */
void enqueue(NodeAksi **front, NodeAksi **rear, Hewan h);
int dequeue(NodeAksi **front, NodeAksi **rear, Hewan *out);
void tampilQueue(NodeAksi *front);

/* Stack (Riwayat & Undo) */
void pushStack(NodeAksi **top, int tipe, Hewan h);
int popStack(NodeAksi **top, NodeAksi *out);
void tampilStack(NodeAksi *top);

#endif