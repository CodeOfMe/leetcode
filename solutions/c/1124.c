// 1124. Longest Well-Performing Interval
#include "common.h"

// seen 字典：分数 -> 首次出现的索引。分数范围被限制在 [-n, n]，
// 用偏移数组 seen[score + n] 直接索引（-1 表示未出现），忠实还原 Python 的 seen。
int longestWPI(int* hours, int hoursSize) {
    int n = hoursSize;
    int* seen = (int*)malloc(sizeof(int) * (2 * n + 1));
    for (int i = 0; i < 2 * n + 1; i++) seen[i] = -1;
    int res = 0, score = 0;
    for (int i = 0; i < n; i++) {
        score += (hours[i] > 8) ? 1 : -1;
        if (score > 0) res = i + 1;
        // seen.setdefault(score, i)
        if (seen[score + n] == -1) seen[score + n] = i;
        // 若 score-1 在 seen 中，更新最长间隔
        if (seen[score - 1 + n] != -1) {
            int cand = i - seen[score - 1 + n];
            if (cand > res) res = cand;
        }
    }
    free(seen);
    return res;
}
