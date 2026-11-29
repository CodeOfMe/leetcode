// 14. Longest Common Prefix
#include "common.h"
class Solution {
public:
    // 逐列比较：只要所有串在 j 位置存在且字符相同，前缀长度 j 就 +1
    string longestCommonPrefix(vector<string>& strs) {
        int j = 0;
        int n = strs.size();
        while (n > 0) {
            bool ok = true;
            for (int i = 1; i < n; i++) {
                if ((int)strs[i].size() <= j || strs[i][j] != strs[i - 1][j]) { ok = false; break; }
            }
            if (!ok || (int)strs[0].size() <= j) break;
            j++;
        }
        return j ? strs[0].substr(0, j) : "";
    }
};
