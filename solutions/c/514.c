// 514. Freedom Trail
#include "common.h"

// 旋转环与键的最小步骤问题。
// index_dict[c] 记录字符 c 在环中的所有位置；dp[i] 记录到达环上位置 i 的最小步骤数。
// 环上两位置 i,j 的距离取顺时针/逆时针的较小者。

int findRotateSteps(char* ring, char* key) {
    int n = (int)strlen(ring);

    // 每个字符在环中的位置列表（按 ASCII 索引）
    int** pos = (int**)malloc(256 * sizeof(int*));
    int* cnt = (int*)calloc(256, sizeof(int));
    for (int c = 0; c < 256; c++) pos[c] = (int*)malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++) {
        unsigned char c = (unsigned char)ring[i];
        pos[c][cnt[c]++] = i;
    }

    int* dp = (int*)calloc(n, sizeof(int));

    // 初始化：key 首字符在环中所有位置，初始步数为到该位置的最小旋转 +1（按下按钮）
    unsigned char first = (unsigned char)key[0];
    for (int t = 0; t < cnt[first]; t++) {
        int i = pos[first][t];
        dp[i] = (i < n - i ? i : n - i) + 1;
    }

    // 遍历 key 的其余字符，更新 dp
    int klen = (int)strlen(key);
    for (int k = 1; k < klen; k++) {
        unsigned char c = (unsigned char)key[k];
        // 忠实还原 Python：pre = c，故源位置集合与目标相同
        for (int a = 0; a < cnt[c]; a++) {
            int i = pos[c][a];
            int best = INT_MAX;
            for (int b = 0; b < cnt[c]; b++) {
                int j = pos[c][b];
                int dist = (i >= j) ? (i - j < n + j - i ? i - j : n + j - i)
                                    : (j - i < n + i - j ? j - i : n + i - j);
                int cand = dp[j] + dist;
                if (cand < best) best = cand;
            }
            dp[i] = best + 1;
        }
    }

    // 结果：key 末字符对应位置的最小 dp
    unsigned char last = (unsigned char)key[klen - 1];
    int res = INT_MAX;
    for (int t = 0; t < cnt[last]; t++) {
        int i = pos[last][t];
        if (dp[i] < res) res = dp[i];
    }

    for (int c = 0; c < 256; c++) free(pos[c]);
    free(pos); free(cnt); free(dp);
    return res;
}
