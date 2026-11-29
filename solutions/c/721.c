// 721. Accounts Merge
#include "common.h"

// 邻接表 + DFS：把同一账户里的邮箱连成边，连通分量即同一人。
// 用唯一邮箱数组 + 索引邻接表模拟 Python 的 defaultdict(list)/set。

static int find_email(char** uniq, int n, const char* mail) {
    for (int i = 0; i < n; i++) if (strcmp(uniq[i], mail) == 0) return i;
    return -1;
}

static void add_edge(int** adj, int* adjlen, int* adjcap, int a, int b) {
    if (adjlen[a] == adjcap[a]) {
        adjcap[a] = adjcap[a] ? adjcap[a] * 2 : 4;
        adj[a] = (int*)realloc(adj[a], sizeof(int) * adjcap[a]);
    }
    adj[a][adjlen[a]++] = b;
}

static void explore(int u, int** adj, int* adjlen, char** uniq,
                    bool* visited, int* q, int* qlen) {
    q[(*qlen)++] = u;
    visited[u] = true;
    for (int k = 0; k < adjlen[u]; k++) {
        int v = adj[u][k];
        if (!visited[v]) explore(v, adj, adjlen, uniq, visited, q, qlen);
    }
}

static int cmp_str(const void* pa, const void* pb) {
    return strcmp(*(const char* const*)pa, *(const char* const*)pb);
}

char*** accountsMerge(char*** accounts, int accountsSize, int* accountsColSize,
                      int* returnSize, int** returnColumnSizes) {
    // 收集唯一邮箱及其所有者名字
    int cap = 1;
    for (int i = 0; i < accountsSize; i++) cap += accountsColSize[i];
    char** uniq = (char**)malloc(sizeof(char*) * cap);
    char** owner = (char**)malloc(sizeof(char*) * cap);
    int n = 0;
    for (int i = 0; i < accountsSize; i++) {
        for (int j = 1; j < accountsColSize[i]; j++) {
            if (find_email(uniq, n, accounts[i][j]) == -1) {
                uniq[n] = strdup(accounts[i][j]);
                owner[n] = accounts[i][0];
                n++;
            }
        }
    }

    // 邻接表：同一账户里相邻不同邮箱之间连边
    int** adj = (int**)calloc(n, sizeof(int*));
    int* adjlen = (int*)calloc(n, sizeof(int));
    int* adjcap = (int*)calloc(n, sizeof(int));
    for (int i = 0; i < accountsSize; i++) {
        for (int j = 1; j + 1 < accountsColSize[i]; j++) {
            if (strcmp(accounts[i][j], accounts[i][j + 1]) != 0) {
                int a = find_email(uniq, n, accounts[i][j]);
                int b = find_email(uniq, n, accounts[i][j + 1]);
                add_edge(adj, adjlen, adjcap, a, b);
                add_edge(adj, adjlen, adjcap, b, a);
            }
        }
    }

    bool* visited = (bool*)calloc(n, sizeof(bool));
    int* q = (int*)malloc(sizeof(int) * n);
    char*** res = (char***)malloc(sizeof(char**) * accountsSize);
    int* colsz = (int*)malloc(sizeof(int) * accountsSize);
    int r = 0;

    for (int i = 0; i < accountsSize; i++) {
        int start = find_email(uniq, n, accounts[i][1]);
        if (!visited[start]) {
            int qlen = 0;
            explore(start, adj, adjlen, uniq, visited, q, &qlen);
            // 按字典序排序邮箱
            char** mails = (char**)malloc(sizeof(char*) * qlen);
            for (int k = 0; k < qlen; k++) mails[k] = uniq[q[k]];
            qsort(mails, qlen, sizeof(char*), cmp_str);
            // 结果行：名字 + 排序后的邮箱
            char** row = (char**)malloc(sizeof(char*) * (qlen + 1));
            row[0] = accounts[i][0];
            for (int k = 0; k < qlen; k++) row[k + 1] = mails[k];
            res[r] = row;
            colsz[r] = qlen + 1;
            r++;
            free(mails);
        }
    }

    *returnSize = r;
    *returnColumnSizes = colsz;
    free(uniq); free(owner); free(adj); free(adjlen); free(adjcap);
    free(visited); free(q);
    return res;
}
