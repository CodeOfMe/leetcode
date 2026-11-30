// 433. Minimum Genetic Mutation
#include "common.h"

// 基因库成员判定：线性扫描 bank，removed[i] 标记是否已访问（避免重复入队）
static char** g_bank;
static int g_bankSize;
static int g_removed[32];

static int inBank(char* s) {
    for (int i = 0; i < g_bankSize; i++) {
        if (!g_removed[i] && strcmp(g_bank[i], s) == 0) return i;
    }
    return -1;
}

// 广度优先逐层扩展，忠实还原 Python：每层尝试替换单个字符
int minMutation(char* start, char* end, char** bank, int bankSize) {
    g_bank = bank;
    g_bankSize = bankSize;
    for (int i = 0; i < bankSize; i++) g_removed[i] = 0;

    static const char genes[4] = {'A', 'G', 'T', 'C'};
    char bfs[8][9];       // 当前层
    int n = 1;
    strcpy(bfs[0], start);
    int cnt = 0;

    while (n > 0) {
        char arr[64][9];  // 下一层
        int m = 0;
        for (int i = 0; i < n; i++) {
            if (strcmp(bfs[i], end) == 0) return cnt;
            for (int j = 0; j < 8; j++) {
                char orig = bfs[i][j];
                for (int k = 0; k < 4; k++) {
                    if (genes[k] == orig) continue;
                    bfs[i][j] = genes[k];
                    int p = inBank(bfs[i]);
                    if (p >= 0 && m < 64) {
                        strcpy(arr[m++], bfs[i]);
                        g_removed[p] = 1; // 命中后从集合移除避免重复访问
                    }
                }
                bfs[i][j] = orig;
            }
        }
        for (int i = 0; i < m; i++) strcpy(bfs[i], arr[i]);
        n = m;
        cnt++;
    }
    return -1;
}
