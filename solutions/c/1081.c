// 1081. Smallest Subsequence of Distinct Characters
#include "common.h"

// 寻找字符串 S 的最短子序列，使其包含 S 中每个不同字符恰好一次（字典序最小）。
char* smallestSubsequence(char* S) {
    int n = (int)strlen(S);
    // last[c] 记录每个字符最后出现的位置，-1 表示尚未出现或已删除
    int last[26];
    for (int i = 0; i < 26; i++) last[i] = -1;
    for (int i = 0; i < n; i++) last[S[i] - 'a'] = i;

    char* res = (char*)malloc(sizeof(char) * (n + 1));
    int rlen = 0;
    res[0] = '\0';
    int left = 0; // 左指针

    // 统计剩余待选字符数
    int remaining = 0;
    for (int c = 0; c < 26; c++) if (last[c] != -1) remaining++;

    while (remaining > 0) {
        // 找到 last 中最小的索引值（即某个剩余字符的最后出现位置）
        int right = INT_MAX;
        for (int c = 0; c < 26; c++)
            if (last[c] != -1 && last[c] < right) right = last[c];

        // 在左区间 [left, right] 内寻找最左侧且不在结果字符串中的最小字符及其索引
        int bestC = -1, bestI = -1;
        for (int i = left; i <= right; i++) {
            int c = S[i] - 'a';
            if (last[c] == -1) continue; // 该字符已选入结果（从 last 中删除）
            if (bestC == -1 || S[i] < S[bestI]) { bestC = c; bestI = i; }
        }

        left = bestI + 1;          // 更新左指针为当前字符的下一个位置
        res[rlen++] = (char)(bestC + 'a'); // 将找到的字符添加到结果
        res[rlen] = '\0';
        last[bestC] = -1;          // 从 last 中删除该字符以防止重复使用
        remaining--;
    }
    return res;
}
