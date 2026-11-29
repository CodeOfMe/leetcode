// 839. Similar String Groups
#include "common.h"

// 先对字符串去重，得到唯一节点，再按 Python 的两种规则建邻接表，最后 DFS 数连通块
int numSimilarGroups(char** A, int ASize) {
    // 去重 -> uniq[]，uniqCnt 个节点
    char** uniq = (char**)malloc(sizeof(char*) * (size_t)ASize);
    int uniqCnt = 0;
    for (int i = 0; i < ASize; i++) {
        int found = 0;
        for (int u = 0; u < uniqCnt; u++)
            if (strcmp(uniq[u], A[i]) == 0) { found = 1; break; }
        if (!found) uniq[uniqCnt++] = A[i];
    }
    int n = uniqCnt;
    // 邻接表（节点数不大，用矩阵邻接 + 度数）
    char (*adj)[ASize] = (char(*)[ASize])calloc((size_t)(n > 0 ? n : 1) * (size_t)ASize, 1);
    int* deg = (int*)calloc((size_t)(n > 0 ? n : 1), sizeof(int));

    int L = (int)strlen(A[0]);
    char* buf = (char*)malloc((size_t)L + 1);
    if ((size_t)ASize >= 2 * (size_t)L) {
        // 分支一：枚举交换两个字符得到变体，检查是否在集合里
        for (int a = 0; a < n; a++) {
            for (int i = 0; i < L - 1; i++)
                for (int j = i + 1; j < L; j++) {
                    strcpy(buf, uniq[a]);
                    char t = buf[i]; buf[i] = buf[j]; buf[j] = t;
                    for (int b = 0; b < n; b++)
                        if (b != a && strcmp(uniq[b], buf) == 0) {
                            adj[a][deg[a]++] = b;
                            adj[b][deg[b]++] = a;
                        }
                }
        }
    } else {
        // 分支二：两两比较，相同字符数 == len-2 视为相似
        for (int a = 0; a < n; a++)
            for (int b = a + 1; b < n; b++) {
                int same = 0;
                for (int i = 0; i < L; i++)
                    if (uniq[a][i] == uniq[b][i]) same++;
                if (same == L - 2) {
                    adj[a][deg[a]++] = b;
                    adj[b][deg[b]++] = a;
                }
            }
    }
    // DFS 数连通块
    char* vis = (char*)calloc((size_t)(n > 0 ? n : 1), 1);
    int* stack = (int*)malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
    int res = 0;
    for (int a = 0; a < n; a++) {
        if (vis[a]) continue;
        res++;
        int top = 0; stack[top++] = a; vis[a] = 1;
        while (top > 0) {
            int v = stack[--top];
            for (int k = 0; k < deg[v]; k++) {
                int w = adj[v][k];
                if (!vis[w]) { vis[w] = 1; stack[top++] = w; }
            }
        }
    }
    free(uniq); free(adj); free(deg); free(buf); free(vis); free(stack);
    return res;
}
