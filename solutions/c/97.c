// 97. Interleaving String
#include "common.h"

// 记忆化：memo[i][j] == 1 表示已算过且为真，2 表示已算过且为假，0 表示未访问
static bool dfs(char* s1, char* s2, char* s3, int i, int j, int k,
                int l1, int l2, int l3, char** memo) {
    char* m = memo[i];
    if (m[j] != 0) return m[j] == 1;

    bool res;
    if (k >= l3)
        res = true; // s3 已全部匹配（长度已校验 l3 == l1 + l2）
    else if (i < l1 && s3[k] == s1[i] && dfs(s1, s2, s3, i + 1, j, k + 1, l1, l2, l3, memo))
        res = true; // 尝试从 s1 取字符
    else if (j < l2 && s3[k] == s2[j] && dfs(s1, s2, s3, i, j + 1, k + 1, l1, l2, l3, memo))
        res = true; // 尝试从 s2 取字符
    else
        res = false;

    m[j] = res ? 1 : 2;
    return res;
}

// 判断 s3 能否由 s1、s2 交错组成
bool isInterleave(char* s1, char* s2, char* s3) {
    int l1 = (int)strlen(s1), l2 = (int)strlen(s2), l3 = (int)strlen(s3);

    // 初步验证长度是否合理
    if (l3 != l1 + l2) return false;

    // 记忆表：(l1+1) x (l2+1)
    char** memo = (char**)calloc(l1 + 1, sizeof(char*));
    for (int i = 0; i <= l1; i++) memo[i] = (char*)calloc(l2 + 1, sizeof(char));

    bool ans = dfs(s1, s2, s3, 0, 0, 0, l1, l2, l3, memo);

    for (int i = 0; i <= l1; i++) free(memo[i]);
    free(memo);
    return ans;
}
