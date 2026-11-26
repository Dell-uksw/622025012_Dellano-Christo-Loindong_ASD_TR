#include <stdio.h>
#include <string.h>
#include "graph.h"

void loadGraph(GraphZona *g, const char *file) {
    FILE *fp = fopen(file, "r");
    if (!fp) {
        g->jumlah = 5;
        const char *z[5] = {"Resepsionis", "Kandang Kucing", "Kandang Anjing", "Ruang Grooming", "Klinik"};
        int m[5][5] = {
            {0,1,1,0,0},
            {1,0,0,1,0},
            {1,0,0,1,1},
            {0,1,1,0,1},
            {0,0,1,1,0}
        };
        for (int i = 0; i < 5; i++) {
            strcpy(g->nama[i], z[i]);
            for (int j = 0; j < 5; j++) g->adj[i][j] = m[i][j];
        }
        saveGraph(g, file);
        return;
    }
    if (fscanf(fp, "%d\n", &g->jumlah) != 1 || g->jumlah <= 0 || g->jumlah > MAX_ZONA) {
        fclose(fp);
        g->jumlah = 5;
        const char *z[5] = {"Resepsionis", "Kandang Kucing", "Kandang Anjing", "Ruang Grooming", "Klinik"};
        int m[5][5] = {
            {0,1,1,0,0},
            {1,0,0,1,0},
            {1,0,0,1,1},
            {0,1,1,0,1},
            {0,0,1,1,0}
        };
        for (int i = 0; i < 5; i++) {
            strcpy(g->nama[i], z[i]);
            for (int j = 0; j < 5; j++) g->adj[i][j] = m[i][j];
        }
        saveGraph(g, file);
        return;
    }
    for (int i = 0; i < g->jumlah; i++) {
        fgets(g->nama[i], MAX_STR, fp);
        g->nama[i][strcspn(g->nama[i], "\r\n")] = '\0';
    }
    for (int i = 0; i < g->jumlah; i++)
        for (int j = 0; j < g->jumlah; j++) fscanf(fp, "%d", &g->adj[i][j]);
    fclose(fp);
}

void saveGraph(GraphZona *g, const char *file) {
    FILE *fp = fopen(file, "w");
    if (!fp) return;
    fprintf(fp, "%d\n", g->jumlah);
    for (int i = 0; i < g->jumlah; i++) fprintf(fp, "%s\n", g->nama[i]);
    for (int i = 0; i < g->jumlah; i++) {
        for (int j = 0; j < g->jumlah; j++) fprintf(fp, "%d ", g->adj[i][j]);
        fprintf(fp, "\n");
    }
    fclose(fp);
}

void tampilGraph(GraphZona *g) {
    for (int i = 0; i < g->jumlah; i++) {
        printf("[%d] %-16s -> Terhubung: ", i, g->nama[i]);
        for (int j = 0; j < g->jumlah; j++) if (g->adj[i][j]) printf("[%d] ", j);
        printf("\n");
    }
}

void bfsGraph(GraphZona *g, int start) {
    int vis[MAX_ZONA] = {0}, q[MAX_ZONA], f = 0, r = 0;
    vis[start] = 1; q[r++] = start;
    printf("Rute BFS: ");
    while (f < r) {
        int u = q[f++];
        printf("[%d] %s -> ", u, g->nama[u]);
        for (int v = 0; v < g->jumlah; v++)
            if (g->adj[u][v] && !vis[v]) { vis[v] = 1; q[r++] = v; }
    }
    printf("SELESAI\n");
}

static void dfsRec(GraphZona *g, int u, int vis[]) {
    vis[u] = 1;
    printf("[%d] %s -> ", u, g->nama[u]);
    for (int v = 0; v < g->jumlah; v++) if (g->adj[u][v] && !vis[v]) dfsRec(g, v, vis);
}

void dfsGraph(GraphZona *g, int start) {
    int vis[MAX_ZONA] = {0};
    printf("Rute DFS: ");
    dfsRec(g, start, vis);
    printf("SELESAI\n");
}