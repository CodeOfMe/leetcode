// 854. K-Similar Strings
#include "common.h"

class Solution {
public:
    // 深搜 + 剪枝：每次找到第一个不匹配位置 i，尝试把满足条件的 s[j] 换到 i
    int kSimilarity(string s1, string s2) {
        int n = (int)s1.size();
        // 栈，元素 (i, cnt, s)
        vector<tuple<int, int, string>> stack;
        stack.emplace_back(0, 0, s1);

        int k = INT_MAX;
        while (!stack.empty()) {
            auto [i, cnt, s] = stack.back();
            stack.pop_back();

            // 找到与 s2 当前位置字符不同的第一个位置 i
            while (i < n && s[i] == s2[i]) i++;

            if (i == n) {
                if (cnt < k) k = cnt;
            } else {
                // 寻找可交换位置 j：s[j] == s2[i] 且 s[j] != s2[j]
                for (int j = i + 1; j < n; j++) {
                    if (s[j] == s2[i] && s[j] != s2[j]) {
                        string ls = s;
                        swap(ls[i], ls[j]);
                        stack.emplace_back(i + 1, cnt + 1, ls);
                    }
                }
            }
        }
        return k;
    }
};
