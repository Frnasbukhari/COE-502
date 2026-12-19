/* Reads the edge list into incoming-edge */
#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int n, m;
    int *in_start;   /* n+1 offsets into in_src */
    int *in_src;     /* m sources, grouped by destination */
    int *out_deg;    /* n */
    int *dangling;   /* nodes with out-degree 0 */
    int n_dangling;
} Graph;

static void die(const char *msg, const char *detail)
{
    fprintf(stderr, "error: %s %s\n", msg, detail ? detail : "");
    exit(1);
}

static char *next_line(FILE *f, char *buf, int size)
{
    while (fgets(buf, size, f))
        if (buf[0] != '#' && buf[0] != '\n' && buf[0] != '\r')
            return buf;
    return NULL;
}

static Graph load_graph(const char *path)
{
    Graph g;
    char line[256];
    FILE *f = fopen(path, "r");
    if (!f) die("cannot open", path);

    if (!next_line(f, line, sizeof line) || sscanf(line, "%d %d", &g.n, &g.m) != 2)
        die("missing 'N M' header in", path);

    int *src = malloc(sizeof(int) * g.m);
    int *dst = malloc(sizeof(int) * g.m);
    g.out_deg  = calloc(g.n, sizeof(int));
    g.in_start = calloc(g.n + 1, sizeof(int));
    g.in_src   = malloc(sizeof(int) * g.m);
    if (!src || !dst || !g.out_deg || !g.in_start || !g.in_src) die("out of memory loading", path);

    for (int e = 0; e < g.m; e++) {
        if (!next_line(f, line, sizeof line) || sscanf(line, "%d %d", &src[e], &dst[e]) != 2)
            die("fewer edges than the header says in", path);
        if (src[e] < 0 || src[e] >= g.n || dst[e] < 0 || dst[e] >= g.n)
            die("node id out of range on line:", line);
        g.out_deg[src[e]]++;
        g.in_start[dst[e] + 1]++;
    }
    fclose(f);

    for (int v = 0; v < g.n; v++) g.in_start[v + 1] += g.in_start[v];
    int *next = malloc(sizeof(int) * g.n);
    memcpy(next, g.in_start, sizeof(int) * g.n);
    for (int e = 0; e < g.m; e++) g.in_src[next[dst[e]]++] = src[e];
    free(next);
    free(src);
    free(dst);

    g.n_dangling = 0;
    g.dangling = malloc(sizeof(int) * g.n);
    for (int v = 0; v < g.n; v++)
        if (g.out_deg[v] == 0) g.dangling[g.n_dangling++] = v;

    return g;
}

static void free_graph(Graph *g)
{
    free(g->in_start);
    free(g->in_src);
    free(g->out_deg);
    free(g->dangling);
}

static void write_ranks(const char *path, const double *pr, int n)
{
    FILE *f = fopen(path, "w");
    if (!f) die("cannot write", path);
    for (int v = 0; v < n; v++) fprintf(f, "%d %.17g\n", v, pr[v]);
    fclose(f);
}

#endif
