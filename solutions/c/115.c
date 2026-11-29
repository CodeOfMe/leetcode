// 115. Distinct Subsequences
#include "common.h"

// 统计 s 的子序列中等于 t 的个数。dp[i] 表示 t[0..i] 当前能被匹配的方案数。
int numDistinct(char* s, char* t) {
    int ls = (int)strlen(s), lt = (int)strlen(t);
    // 构造集合与索引表：用字母表（ASCII）直接索引即可
    int indexHead[128];     // 每个字符在 t 中的首个索引链表头
    int nextIdx[6000];      // t 长度上界内的链表 next（覆盖 LeetCode 约束）
    for (int c = 0; c < 128; c++) indexHead[c] = -1;
    // 倒序建立索引链表，使遍历顺序为升序
    for (int i = lt - 1; i >= 0; i--) {
        unsigned char ch = (unsigned char)t[i];
        nextIdx[i] = indexHead[ch];
        indexHead[ch] = i;
    }
    int* dp = (int*)malloc(sizeof(int) * (lt > 0 ? lt : 1));
    for (int i = 0; i < lt; i++) dp[i] = 0;
    for (int k = 0; k < ls; k++) {
        unsigned char c = (unsigned char)s[k];
        if (c < 128 && indexHead[c] != -1) {
            // 按索引升序更新 t 中所有等于 c 的位置
            // 由于链表是升序（倒序建表），直接顺序遍历
            for (int i = indexHead[c]; i != -1; i = nextIdx[i]) {
                dp[i] += (i > 0) ? dp[i - 1] : 1;
            }
        }
    }
    int res = lt > 0 ? dp[lt - 1] : 0;
    free(dp);
    return res;
}
