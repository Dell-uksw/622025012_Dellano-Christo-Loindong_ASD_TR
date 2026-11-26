#ifndef GRAPH_H
#define GRAPH_H

#include "utils.h"

#define MAX_ZONA 5

typedef struct {
    int jumlah;
    char nama[MAX_ZONA][MAX_STR];
    int adj[MAX_ZONA][MAX_ZONA];
} GraphZona;

void loadGraph(GraphZona *g, const char *file);
void saveGraph(GraphZona *g, const char *file);
void tampilGraph(GraphZona *g);
void bfsGraph(GraphZona *g, int start);
void dfsGraph(GraphZona *g, int start);

#endif