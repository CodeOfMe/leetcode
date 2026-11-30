// 467. Unique Substrings in Wraparound String
#include "common.h"

// 统计每个字符作为结尾的最长缠绕子串长度，最后求和。
// Python 的 (ord(j)-ord(i)) % 26 == 1 对负数取模非负，等价于 diff==1 或 diff==-25（z->a）。
int findSubstringInWraproundString(char *p) {
    int res[26];
    for (int i = 0; i < 26; i++) res[i] = 0;
    // 初始化：出现过的字符至少为 1（对应 Python 的 {i:1 for i in p}）
    for (char *q = p; *q; q++) res[*q - 'a'] = 1;

    int l = 1;
    for (int i = 0; p[i] && p[i + 1]; i++) {
        int diff = p[i + 1] - p[i];
        // 判断是否构成缠绕序列，并更新当前子串长度
        l = (diff == 1 || diff == -25) ? l + 1 : 1;
        // 更新结果数组中每个字符的最大子串长度
        int idx = p[i + 1] - 'a';
        if (l > res[idx]) res[idx] = l;
    }

    int sum = 0;
    for (int i = 0; i < 26; i++) sum += res[i];
    return sum;
}
