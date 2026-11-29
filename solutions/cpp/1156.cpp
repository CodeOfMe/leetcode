// 1156. Swap For Longest Repeated Character Substring
#include "common.h"
class Solution {
public:
    int maxRepOpt1(string text) {
        // 统计每个字符总次数
        unordered_map<char, int> count;
        for (char c : text) count[c]++;
        // 用 groupby 思路分组 (字符, 连续长度)
        vector<pair<char, int>> A;
        for (int i = 0; i < (int)text.size(); ) {
            int j = i;
            while (j < (int)text.size() && text[j] == text[i]) j++;
            A.push_back({text[i], j - i});
            i = j;
        }
        int res = 0;
        for (auto& [c, k] : A) res = max(res, min(k + 1, count[c]));
        for (int i = 1; i + 1 < (int)A.size(); i++) {
            if (A[i - 1].first == A[i + 1].first && A[i].second == 1) {
                res = max(res, min(A[i - 1].second + A[i + 1].second + 1, count[A[i + 1].first]));
            }
        }
        return res;
    }
};
