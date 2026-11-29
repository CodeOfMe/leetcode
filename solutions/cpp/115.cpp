// 115. Distinct Subsequences
#include "common.h"

class Solution {
public:
    // 统计 s 的子序列中等于 t 的个数。dp[i] 表示 t[0..i] 当前匹配方案数。
    int numDistinct(string s, string t) {
        unordered_set<char> chars(t.begin(), t.end());
        unordered_map<char, vector<int>> index;   // 每个字符在 t 中的索引列表
        for (int i = 0; i < (int)t.size(); i++) index[t[i]].push_back(i);
        vector<int> dp(t.size(), 0);
        for (char c : s) {
            if (chars.count(c)) {
                // 按索引升序更新 t 中所有等于 c 的位置
                for (int i : index[c])
                    dp[i] += (i > 0) ? dp[i - 1] : 1;
            }
        }
        return t.empty() ? 0 : dp.back();
    }
};
