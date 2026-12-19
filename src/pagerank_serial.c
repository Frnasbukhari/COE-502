/* Serial PageRank  */
#include <math.h>
#include <omp.h>   /* for omp_get_wtime */
#include "graph.h"

#define D 0.85

/* returns number of iterations */
static int pagerank(const Graph *g, double **pr, double **pr_new, double *contrib,
                    int max_iter, double tol, double *max_change)
{
    int n = g->n, it = 0;
    double *old = *pr, *new = *pr_new;

    for (int v = 0; v < n; v++) old[v] = 1.0 / n;

    while (it < max_iter) {
        double dangling_sum = 0;
        for (int k = 0; k < g->n_dangling; k++) dangling_sum += old[g->dangling[k]];

        for (int u = 0; u < n; u++)
            contrib[u] = g->out_deg[u] ? old[u] / g->out_deg[u] : 0;

        double base = (1 - D) / n + D * dangling_sum / n;
        double change = 0;
        for (int v = 0; v < n; v++) {
            double sum = 0;
            for (int e = g->in_start[v]; e < g->in_start[v + 1]; e++)
                sum += contrib[g->in_src[e]];
            new[v] = base + D * sum;
            double diff = fabs(new[v] - old[v]);
            if (diff > change) change = diff;
        }

        double *t = old; old = new; new = t;
        it++;
        *max_change = change;
        if (change < tol) break;
    }
    *pr = old;
    *pr_new = new;
    return it;
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "usage: %s <graph> [-i max_iter] [-t tol] [-o ranks_file]\n", argv[0]);
        return 1;
    }
    int max_iter = 100;
    double tol = 1e-10;
    const char *out = NULL;
    for (int a = 2; a < argc; a++) {
        if      (!strcmp(argv[a], "-i") && a + 1 < argc) max_iter = atoi(argv[++a]);
        else if (!strcmp(argv[a], "-t") && a + 1 < argc) tol = atof(argv[++a]);
        else if (!strcmp(argv[a], "-o") && a + 1 < argc) out = argv[++a];
        else { fprintf(stderr, "unknown argument: %s\n", argv[a]); return 1; }
    }

    Graph g = load_graph(argv[1]);
    printf("graph %s: N=%d M=%d dangling=%d\n", argv[1], g.n, g.m, g.n_dangling);

    double *pr = malloc(sizeof(double) * g.n);
    double *pr_new = malloc(sizeof(double) * g.n);
    double *contrib = malloc(sizeof(double) * g.n);
    double max_change = 0;

    double t0 = omp_get_wtime();
    int iters = pagerank(&g, &pr, &pr_new, contrib, max_iter, tol, &max_change);
    double time = omp_get_wtime() - t0;

    double sum = 0;
    for (int v = 0; v < g.n; v++) sum += pr[v];
    if (out) write_ranks(out, pr, g.n);

    printf("result mode=serial schedule=none chunk=0 threads=1 iters=%d max_change=%.6e "
           "rank_sum=%.12f time=%.6f\n", iters, max_change, sum, time);

    free(pr); free(pr_new); free(contrib);
    free_graph(&g);
    return 0;
}
