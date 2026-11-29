// 1092. Shortest Common Supersequence
#include "common.h"

// 计算两个字符串的最长公共子序列(LCS)。
// Python 用字符串 DP；这里用长度 DP + 回溯重建 LCS，保持同样的算法与并列取舍
// （字符不同时取较长者，等长时优先取 dp[i-1][j]）。
static char* compute_lcs1092(const char* s, const char* t) {
    int m = (int)strlen(s), n = (int)strlen(t);
    // dp[i][j] 为 s[:i] 与 t[:j] 的 LCS 长度
    int* dp = (int*)calloc((size_t)(m + 1) * (n + 1), sizeof(int));
    #define DP(i, j) dp[(size_t)(i) * (n + 1) + (j)]
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (s[i - 1] != t[j - 1])
                DP(i, j) = DP(i - 1, j) > DP(i, j - 1) ? DP(i - 1, j) : DP(i, j - 1);
            else
                DP(i, j) = DP(i - 1, j - 1) + 1;
        }
    }

    // 回溯重建 LCS 字符串（与 Python 的并列取舍一致）
    int lcsLen = DP(m, n);
    char* lcs = (char*)malloc(lcsLen + 1);
    int i = m, j = n, k = lcsLen;
    while (i > 0 && j > 0) {
        if (s[i - 1] == t[j - 1]) {
            lcs[--k] = s[i - 1];
            i--; j--;
        } else if (DP(i - 1, j) >= DP(i, j - 1)) {
            i--; // 等长时优先上移，对应 Python 取 dp[i-1][j]
        } else {
            j--;
        }
    }
    lcs[lcsLen] = '\0';
    free(dp);
    return lcs;
    #undef DP
}

// 返回 str1 与 str2 的最短公共超序列
char* shortestCommonSupersequence(char* str1, char* str2) {
    char* lcs = compute_lcs1092(str1, str2);
    int m = (int)strlen(str1), n = (int)strlen(str2);
    int lcsLen = (int)strlen(lcs);

    // 结果长度上界为 m + n
    char* ans = (char*)malloc(m + n + 1);
    int alen = 0;
    int i = 0, j = 0;

    // 遍历 LCS 中的每个字符 ch
    for (int p = 0; p < lcsLen; p++) {
        char ch = lcs[p];
        while (i < m && str1[i] != ch) ans[alen++] = str1[i++];
        while (j < n && str2[j] != ch) ans[alen++] = str2[j++];
        // 添加当前字符 ch，并更新指针 i 和 j
        ans[alen++] = ch;
        i++; j++;
    }
    // 追加剩余部分 str1[i:] 与 str2[j:]
    while (i < m) ans[alen++] = str1[i++];
    while (j < n) ans[alen++] = str2[j++];
    ans[alen] = '\0';

    free(lcs);
    return ans;
}
