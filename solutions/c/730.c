// 730. Count Different Palindromic Subsequences
#include "common.h"

#define MOD 1000000007

static const char* gS;
static int gLen;
static int memo[1000][1000];  // 缓存字典 (i, j) -> result，初始化为 -1 表示未计算

// 在子串 S[i..j] 中找字符 x 第一次出现的位置，找不到返回 -1
static int findFirst(char x, int i, int j) {
    for (int k = i; k <= j; k++) if (gS[k] == x) return k;
    return -1;
}

// 在子串 S[i..j] 中找字符 x 最后出现的位置，找不到返回 -1
static int findLast(char x, int i, int j) {
    for (int k = j; k >= i; k--) if (gS[k] == x) return k;
    return -1;
}

// 递归计算区间 [i, j] 内不同回文子序列数
static int dfs(int i, int j) {
    if (i > j) return 0;
    if (memo[i][j] != -1) return memo[i][j];

    long long cnt = 0;
    // 遍历 'a','b','c','d' 四个字符，尝试找到它们在当前子串中的位置
    for (int x = 0; x < 4; x++) {
        char c = 'a' + x;
        int l = findFirst(c, i, j);
        if (l == -1) continue;  // 没有找到对应字符时跳过
        int r = findLast(c, i, j);

        if (l != r) {
            // 左右边界不同，递归计算中间部分回文数并加 2（含边界）
            cnt += dfs(l + 1, r - 1) + 2;
        } else {
            // 左右边界相同，直接计数 +1
            cnt += 1;
        }
    }

    memo[i][j] = (int)(cnt % MOD);
    return memo[i][j];
}

int countPalindromicSubsequences(char* S) {
    // 设置模数和缓存，从整个字符串两端开始递归计算
    gS = S;
    gLen = (int)strlen(S);
    for (int i = 0; i < gLen; i++)
        for (int j = 0; j < gLen; j++)
            memo[i][j] = -1;

    if (gLen == 0) return 0;
    return dfs(0, gLen - 1);
}
