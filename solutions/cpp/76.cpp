// 76. Minimum Window Substring
#include "common.h"
class Solution {
public:
    // 忠实还原 Python 思路：先扩张右端直到覆盖 t 的全部不同字符，
    // 再滑动窗口收缩左端，记录最小覆盖子串。
    string minWindow(string& s, string& t) {
        unordered_map<char, int> cnt_s, cnt_t;
        int n = (int)s.size();
        for (char c : t) cnt_t[c]++;
        int distinct = (int)cnt_t.size();
        int left = 0, r = -1;
        int L = 0, l = 0;
        // 扩张右端直到覆盖 t 的全部不同字符
        while (left < distinct) {
            r++;
            if (r >= n) return "";   // 超出 s 长度，返回空串
            cnt_s[s[r]]++;
            if (cnt_t.count(s[r]) && cnt_s[s[r]] == cnt_t[s[r]]) left++;
        }
        int R = r;
        cnt_s[s[r]]--;
        // 滑动窗口寻找最小覆盖子串的右边界
        while (l < r && r < n) {
            cnt_s[s[r]]++;
            while (!cnt_t.count(s[l]) || cnt_s[s[l]] > cnt_t[s[l]]) {
                cnt_s[s[l]]--;
                l++;
            }
            if (r - l < R - L) { L = l; R = r; }
            r++;
        }
        return s.substr(L, R - L + 1);
    }
};
