#include <stdio.h>
#include <stdlib.h>
#include "service.h"

void enqueue(NodeAksi **front, NodeAksi **rear, Hewan h) {
    NodeAksi *n = (NodeAksi *)malloc(sizeof(NodeAksi));
    n->data = h; n->next = NULL;
    if (*rear == NULL) *front = *rear = n;
    else { (*rear)->next = n; *rear = n; }
}

int dequeue(NodeAksi **front, NodeAksi **rear, Hewan *out) {
    if (*front == NULL) return 0;
    NodeAksi *tmp = *front;
    if (out) *out = tmp->data;
    *front = (*front)->next;
    if (*front == NULL) *rear = NULL;
    free(tmp);
    return 1;
}

void tampilQueue(NodeAksi *front) {
    if (!front) { printf("[i] Antrean grooming kosong.\n"); return; }
    int no = 1;
    for (NodeAksi *c = front; c != NULL; c = c->next)
        printf("%d. [ID %d] %s (%s)\n", no++, c->data.id, c->data.nama, c->data.jenis);
}

void pushStack(NodeAksi **top, int tipe, Hewan h) {
    NodeAksi *n = (NodeAksi *)malloc(sizeof(NodeAksi));
    n->tipe = tipe; n->data = h; n->next = *top;
    *top = n;
}

int popStack(NodeAksi **top, NodeAksi *out) {
    if (*top == NULL) return 0;
    NodeAksi *tmp = *top;
    if (out) *out = *tmp;
    *top = (*top)->next;
    free(tmp);
    return 1;
}

void tampilStack(NodeAksi *top) {
    if (!top) { printf("[i] Riwayat transaksi kosong.\n"); return; }
    for (NodeAksi *c = top; c != NULL; c = c->next)
        printf("- [%s] ID %d: %s\n", c->tipe == 1 ? "TAMBAH" : "HAPUS", c->data.id, c->data.nama);
}