// 1208. Get Equal Substrings Within Budget
#include "common.h"
class Solution {
public:
    // 滑动窗口：在总花费不超过 mx 的前提下，求最长子串长度
    int equalSubstring(string s, string t, int mx) {
        int n = s.size();
        int i = 0, j = 0;
        for (j = 0; j < n; j++) {
            mx -= abs(s[j] - t[j]);
            if (mx < 0) {
                // 预算不足，缩小左边界并恢复对应消耗
                mx += abs(s[i] - t[i]);
                i++;
            }
        }
        return j - i + 1;
    }
};
