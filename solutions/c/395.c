// 395. Longest Substring with At Least K Repeating Characters
#include "common.h"

// 递归实现：在子串 [lo, hi) 上求满足条件的最长子串长度
static int solve(const char* s, int lo, int hi, int k) {
    int len = hi - lo;
    // 统计每个字符在当前子串中的出现次数
    int count[26] = {0};
    for (int i = lo; i < hi; i++) count[s[i] - 'a']++;

    // 获取所有出现次数小于 k 的字符的位置索引，包括首尾位置
    int* br = (int*)malloc(sizeof(int) * (len + 2));
    int bn = 0;
    br[bn++] = lo - 1;
    for (int i = lo; i < hi; i++) {
        if (count[s[i] - 'a'] < k) br[bn++] = i;
    }
    br[bn++] = hi;

    // 如果分割后的子串只有一个，则返回原字符串长度；
    // 否则递归计算每个子串的最大满足条件的长度并取最大值
    int best;
    if (bn == 2) {
        best = len;
    } else {
        best = 0;
        for (int i = 1; i < bn; i++) {
            int sub = solve(s, br[i - 1] + 1, br[i], k);
            if (sub > best) best = sub;
        }
    }
    free(br);
    return best;
}

int longestSubstring(char* s, int k) {
    return solve(s, 0, (int)strlen(s), k);
}
