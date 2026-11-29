// 241. Different Ways to Add Parentheses
#include "common.h"

// 根据操作符计算
static int calc(int l, char op, int r) {
    if (op == '+') return l + r;
    if (op == '-') return l - r;
    return l * r;
}

// 递归求解 [lo, hi) 区间内表达式的所有可能结果
static int solve(const char* s, int lo, int hi, int* out, int* outSize) {
    // 若整段都是数字，直接返回该数字
    int allDigit = 1;
    for (int i = lo; i < hi; i++)
        if (s[i] < '0' || s[i] > '9') { allDigit = 0; break; }
    if (allDigit) {
        int v = 0;
        for (int i = lo; i < hi; i++) v = v * 10 + (s[i] - '0');
        out[(*outSize)++] = v;
        return 1;
    }
    for (int i = lo; i < hi; i++) {
        char c = s[i];
        if (c == '-' || c == '+' || c == '*') {
            int l[1024]; int ls = 0;
            int r[1024]; int rs = 0;
            solve(s, lo, i, l, &ls);
            solve(s, i + 1, hi, r, &rs);
            for (int a = 0; a < ls; a++)
                for (int b = 0; b < rs; b++)
                    out[(*outSize)++] = calc(l[a], c, r[b]);
        }
    }
    return 1;
}

int* diffWaysToCompute(char* expression, int* returnSize) {
    int* out = (int*)malloc(sizeof(int) * 4096);
    *returnSize = 0;
    solve(expression, 0, (int)strlen(expression), out, returnSize);
    return out;
}
