// 1208. Get Equal Substrings Within Budget
#include "common.h"

// 滑动窗口：在总花费不超过 mx 的前提下，求最长子串长度
int equalSubstring(char* s, char* t, int mx) {
    int n = strlen(s);
    int i = 0;
    int j = 0;
    for (j = 0; j < n; j++) {
        int d = s[j] - t[j];
        if (d < 0) d = -d;
        mx -= d;
        if (mx < 0) {
            // 预算不足，缩小左边界并恢复对应消耗
            int di = s[i] - t[i];
            if (di < 0) di = -di;
            mx += di;
            i++;
        }
    }
    return j - i + 1;
}
