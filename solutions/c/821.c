// 821. Shortest Distance to a Character
#include "common.h"

// 两次扫描：正向记录到左侧最近 C 的距离，反向记录到右侧最近 C 的距离，取较小者。
int* shortestToChar(char* S, char C, int* returnSize) {
    int n = (int)strlen(S);
    int* res = (int*)malloc(sizeof(int) * n);
    *returnSize = n;
    int prev = -n - 1;
    for (int i = 0; i < n; i++) {
        if (S[i] == C) prev = i;
        res[i] = i - prev;
    }
    prev = 2 * n + 1;
    for (int i = n - 1; i >= 0; i--) {
        if (S[i] == C) prev = i;
        if (prev - i < res[i]) res[i] = prev - i;
    }
    return res;
}
