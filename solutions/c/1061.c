// 1061. Lexicographically Smallest Equivalent String
#include "common.h"

// 并查集：parent[c] 表示字符 c 所在等价类的父节点，root 返回最小等价类代表字母
static int parent1061[26];

static int root1061(int c) {
    return parent1061[c] == c ? c : root1061(parent1061[c]);
}

char* smallestEquivalentString(char* A, char* B, char* S) {
    // 初始化每个小写字母为其自身父节点
    for (int i = 0; i < 26; i++) parent1061[i] = i;

    // 遍历字符串 A 和 B，合并它们对应的等价类
    for (int k = 0; A[k] != '\0'; k++) {
        int p1 = root1061(A[k] - 'a');
        int p2 = root1061(B[k] - 'a');
        if (p1 <= p2)
            parent1061[p2] = p1; // 较大等价类的根指向较小等价类的根
        else
            parent1061[p1] = p2;
    }

    // 遍历字符串 S，返回每个字符对应的最小等价类代表字母构成的新字符串
    int n = (int)strlen(S);
    char* res = (char*)malloc(sizeof(char) * (n + 1));
    for (int i = 0; i < n; i++)
        res[i] = (char)(root1061(S[i] - 'a') + 'a');
    res[n] = '\0';
    return res;
}
