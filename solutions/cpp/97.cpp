// 97. Interleaving String
#include "common.h"
class Solution {
    int l1, l2, l3;
    string s1, s2, s3;
    vector<vector<int>> memo; // 1 真，2 假，0 未访问

    // 记忆化搜索：能否用 s1[i:]、s2[j:] 交错拼出 s3[k:]
    bool dfs(int i, int j, int k) {
        if (memo[i][j] != 0) return memo[i][j] == 1;
        bool res;
        if (k >= l3)
            res = true; // s3 已全部匹配（长度已校验 l3 == l1 + l2）
        else if (i < l1 && s3[k] == s1[i] && dfs(i + 1, j, k + 1))
            res = true; // 尝试从 s1 取字符
        else if (j < l2 && s3[k] == s2[j] && dfs(i, j + 1, k + 1))
            res = true; // 尝试从 s2 取字符
        else
            res = false;
        memo[i][j] = res ? 1 : 2;
        return res;
    }

public:
    // 判断 s3 能否由 s1、s2 交错组成
    bool isInterleave(string s1_, string s2_, string s3_) {
        s1 = s1_; s2 = s2_; s3 = s3_;
        l1 = s1.size(); l2 = s2.size(); l3 = s3.size();
        if (l3 != l1 + l2) return false; // 初步验证长度是否合理
        memo.assign(l1 + 1, vector<int>(l2 + 1, 0));
        return dfs(0, 0, 0);
    }
};
