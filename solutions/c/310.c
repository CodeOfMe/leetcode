// 310. Minimum Height Trees (Minimum Height Trees)
#include "common.h"

// Topological leaf-peeling: iteratively strip leaves, the last one or two
// remaining nodes are the roots that minimize tree height.
int* findMinHeightTrees(int n, int** edges, int edgesSize, int* edgesColSize, int* returnSize) {
    (void)edgesColSize;
    int* res = (int*)malloc(sizeof(int) * 2);
    *returnSize = 0;

    if (n == 1) { res[0] = 0; *returnSize = 1; return res; }

    // Build the adjacency list: count degrees first, then fill
    int* deg = (int*)calloc(n, sizeof(int));
    for (int e = 0; e < edgesSize; e++) {
        int i = edges[e][0], j = edges[e][1];
        deg[i]++; deg[j]++;
    }
    int* adj[n];             // Per-node neighbor lists, sized by degree
    int pos[n];
    for (int i = 0; i < n; i++) { adj[i] = (int*)malloc(sizeof(int) * (deg[i] ? deg[i] : 1)); pos[i] = 0; }
    for (int e = 0; e < edgesSize; e++) {
        int i = edges[e][0], j = edges[e][1];
        adj[i][pos[i]++] = j;
        adj[j][pos[j]++] = i;
    }

    // Find all leaf nodes (degree is 1)
    int* leaves = (int*)malloc(sizeof(int) * n);
    int* newleaves = (int*)malloc(sizeof(int) * n);
    int lcnt = 0;
    for (int i = 0; i < n; i++) if (deg[i] == 1) leaves[lcnt++] = i;

    int remaining = n;
    while (remaining > 2) {
        remaining -= lcnt;           // Update the node count
        int ncnt = 0;
        for (int k = 0; k < lcnt; k++) {
            int i = leaves[k];
            deg[i] = 0;
            // Remove the leaf and update the neighbor table (only the one surviving neighbor matters)
            for (int t = 0; t < pos[i]; t++) {
                int j = adj[i][t];
                if (deg[j] > 0) {
                    deg[j]--;
                    if (deg[j] == 1) newleaves[ncnt++] = j;
                    break;
                }
            }
        }
        int* tmp = leaves; leaves = newleaves; newleaves = tmp;
        lcnt = ncnt;
    }

    for (int k = 0; k < lcnt; k++) res[k] = leaves[k];
    *returnSize = lcnt;

    for (int i = 0; i < n; i++) free(adj[i]);
    free(deg); free(leaves); free(newleaves);
    return res;
}
