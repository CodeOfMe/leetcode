// 940. Distinct Subsequences II
#include "common.h"

// 计算字符串所有不同子序列的个数，结果对 10^9+7 取模
int distinctSubseqII(char* s) {
    const long long MOD = 1000000007LL;
    long long res = 0;
    long long end[26];
    for (int i = 0; i < 26; i++) end[i] = 0;  // 记录每个字符上次出现时的结果
    for (int i = 0; s[i]; i++) {
        int c = s[i] - 'a';
        long long newRes = (res * 2 + 1 - end[c]) % MOD;
        if (newRes < 0) newRes += MOD;         // 对齐 Python 的非负取模
        long long newEnd = res + 1;
        res = newRes;
        end[c] = newEnd;
    }
    return (int)(res % MOD);
}
