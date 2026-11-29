// 1177. Can Make Palindrome from Substring
#include "common.h"

// 前缀异或掩码：pref[i] 的第 c 位表示 s[0..i) 中字符 c 出现次数的奇偶。
// 子串 [l,r] 内出现奇数次的字符数 = popcount(pref[l] ^ pref[r+1])。
// 与 Python 版一致：奇数个数 - 2*k <= 1 时可以用最多 k 次替换变成回文。
static int popcnt(unsigned int x) {
    int c = 0;
    while (x) { x &= x - 1; c++; }
    return c;
}

bool* canMakePaliQueries(char* s, int** queries, int queriesSize, int* queriesColSize, int* returnSize) {
    int n = (int)strlen(s);
    unsigned int* pref = (unsigned int*)malloc(sizeof(unsigned int) * (n + 1));
    pref[0] = 0;
    for (int i = 0; i < n; i++) {
        pref[i + 1] = pref[i] ^ (1u << (s[i] - 'a'));
    }
    bool* res = (bool*)malloc(sizeof(bool) * queriesSize);
    *returnSize = queriesSize;
    for (int t = 0; t < queriesSize; t++) {
        int i = queries[t][0], j = queries[t][1], k = queries[t][2];
        int odd = popcnt(pref[i] ^ pref[j + 1]);
        res[t] = (odd - k * 2 <= 1);
    }
    free(pref);
    return res;
}
