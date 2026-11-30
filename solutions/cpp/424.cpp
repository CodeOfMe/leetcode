// 424. 替换后的最长重复字符
#include "common.h"
class Solution {
public:
    int characterReplacement(string s, int k) {
        int n = (int)s.size();
        // 初始化计数数组、起始位置和结束位置
        vector<int> dic(26, 0);
        int start = 0, end = 0;
        for (end = 1; end <= n; end++) {
            dic[s[end - 1] - 'A'] += 1;
            // 求当前窗口中出现次数最多的字符的计数
            int mx = *max_element(dic.begin(), dic.end());
            // 如果当前窗口需要替换的字符数超过 k，则缩小窗口
            if (end - start - mx > k) {
                dic[s[start] - 'A'] -= 1;
                start += 1;
            }
        }
        // 结束位置减去起始位置即为最大长度
        return end - start;
    }
};
