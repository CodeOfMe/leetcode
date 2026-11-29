// 5. Longest Palindromic Substring
#include "common.h"
class Solution {
public:
    string longestPalindrome(string s) {
        int n = s.size();
        int bl = 0, br = 0, best = -1;  // 最优回文的区间 [bl, br)

        // 检查并扩展回文子串的辅助函数：从 (l,r) 向两边扩张，返回半开区间
        auto check = [&](int l, int r) -> pair<int,int> {
            while (l >= 0 && r < n && s[l] == s[r]) { l--; r++; }
            return {l + 1, r};
        };

        // 构建所有可能的奇数长度回文子串
        for (int i = 0; i < n; i++) {
            auto [l, r] = check(i, i);
            if (r - l > best) { best = r - l; bl = l; br = r; }
        }
        // 构建所有可能的偶数长度回文子串（仅当相邻两字符相等）
        for (int i = 0; i + 1 < n; i++) {
            if (s[i] == s[i + 1]) {
                auto [l, r] = check(i, i + 1);
                if (r - l > best) { best = r - l; bl = l; br = r; }
            }
        }
        if (best < 0) return "";
        return s.substr(bl, best);  // 返回最长的回文子串
    }
};
