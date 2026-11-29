// 761. Special Binary String
#include "common.h"

// 特殊串递归构造：扫描 S，count 归零处切出一个 "1...0" 子串，
// 递归处理其内部，得到 '1' + 内部最大值 + '0'；最后把所有子串升序排序再反转拼接。
static int cmp_str(const void* a, const void* b) {
    return strcmp(*(char* const*)a, *(char* const*)b);
}

static char* build(const char* s, int n) {
    char* res[100]; int nres = 0;
    int count = 0, i = 0;
    for (int j = 0; j < n; j++) {
        if (s[j] == '1') count++; else count--;
        if (count == 0) {
            // 递归构造内部子序列 S[i+1 .. j-1]
            char* inner = build(s + i + 1, j - i - 1);
            int llen = (int)strlen(inner);
            char* piece = (char*)malloc(1 + llen + 1 + 1);
            piece[0] = '1';
            memcpy(piece + 1, inner, llen);
            piece[1 + llen] = '0';
            piece[1 + llen + 1] = '\0';
            free(inner);
            res[nres++] = piece;
            i = j + 1;
        }
    }
    // 升序排序后反转（即降序）拼接，得到最大值
    qsort(res, nres, sizeof(char*), cmp_str);
    int total = 0;
    for (int k = 0; k < nres; k++) total += (int)strlen(res[k]);
    char* out = (char*)malloc(total + 1);
    out[0] = '\0';
    for (int k = nres - 1; k >= 0; k--) { strcat(out, res[k]); free(res[k]); }
    return out;
}

char* makeLargestSpecial(char* s) {
    return build(s, (int)strlen(s));
}
