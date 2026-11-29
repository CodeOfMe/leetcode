// 842. Split Array into Fibonacci Sequence
#include "common.h"

static const char* gS;
static int gLen;
static long long gMx;
static long long g_best[100];
static int g_best_n, g_found;

// 返回子串 [from, from+len) 的数值（前导零已在外层过滤）
static long long parseSub(int from, int len) {
    long long v = 0;
    for (int i = 0; i < len; i++) v = v * 10 + (gS[from + i] - '0');
    return v;
}
static int numDigits(long long x) {
    int l = 0;
    do { l++; x /= 10; } while (x > 0);
    return l;
}

// 深度优先：arr 为已确定的序列（长度 n），下一个待匹配位置为 i（对应 Python 的 dfs）
static int dfs(long long* arr, int n, int i) {
    if (i == gLen) {  // 整个串被完整匹配
        for (int k = 0; k < n; k++) g_best[k] = arr[k];
        g_best_n = n; g_found = 1;
        return 1;
    }
    long long sm = arr[n - 2] + arr[n - 1];
    int l = numDigits(sm);
    if (i + l > gLen) return 0;
    long long nw = parseSub(i, l);
    // 新数须等于前两数之和、且不超过 32 位上界（对齐 Python 的 mx），且匹配则递归
    if (nw == sm && sm >= 0 && sm < gMx) {
        arr[n] = sm;
        if (dfs(arr, n + 1, i + l)) return 1;
    }
    return 0;
}

int* splitIntoFibonacci(char* s, int* returnSize) {
    gS = s;
    gLen = (int)strlen(s);
    gMx = 2147483647LL;  // 2**31 - 1
    g_found = 0;
    // getStarter: 枚举前两个数 s1=S[:i], s2=S[i:j]
    for (int i = 1; i <= gLen - 2 && !g_found; i++) {
        if (gS[0] == '0' && i > 1) break;  // s1 前导零，再往后只会更长，直接停
        for (int j = i + 1; j <= gLen - 1 && !g_found; j++) {
            if (gS[i] == '0' && j - i > 1) break;  // s2 前导零
            long long p1 = parseSub(0, i), p2 = parseSub(i, j - i);
            long long arr[100];
            arr[0] = p1; arr[1] = p2;
            dfs(arr, 2, j);
        }
    }
    int* res;
    if (g_found) {
        res = (int*)malloc(sizeof(int) * (size_t)g_best_n);
        for (int k = 0; k < g_best_n; k++) res[k] = (int)g_best[k];
        *returnSize = g_best_n;
    } else {
        res = (int*)malloc(sizeof(int));
        *returnSize = 0;
    }
    return res;
}
