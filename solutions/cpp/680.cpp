// 680. Valid Palindrome II
#include "common.h"
class Solution {
public:
    // 双指针向内收缩，遇到不等时尝试删左或删右（各走一次纯回文判断）
    bool validPalindrome(string s) {
        return dfs(s, 0, (int)s.size() - 1, 0);
    }
private:
    bool dfs(const string& s, int l, int r, int cnt) {
        while (l < r && s[l] == s[r]) { l++; r--; }
        if (l >= r) return true;
        if (cnt > 0) return false;
        return dfs(s, l + 1, r, 1) || dfs(s, l, r - 1, 1);
    }
};
