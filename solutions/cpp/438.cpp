// 438. Find All Anagrams in a String
#include "common.h"

// 滑动窗口：维护窗口内字符计数，与 p 的计数比较，相等即找到一个异位词起点。
class Solution {
public:
    vector<int> findAnagrams(string s, string p) {
        vector<int> out;
        int n = (int)s.size(), m = (int)p.size();
        array<int, 26> s_counter{}, p_counter{};
        // 初始窗口为 s[:m-1]
        for (int i = 0; i < m - 1 && i < n; i++) s_counter[s[i] - 'a']++;
        for (int i = 0; i < m; i++) p_counter[p[i] - 'a']++;

        for (int i = m - 1; i < n; i++) {
            s_counter[s[i] - 'a']++;
            if (s_counter == p_counter) out.push_back(i - m + 1);
            // 移除窗口最左字符，保持窗口大小不变
            s_counter[s[i - m + 1] - 'a']--;
        }
        return out;
    }
};
