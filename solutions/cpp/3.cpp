// 3. Longest Substring Without Repeating Characters
#include "common.h"
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        unordered_map<char, int> charMap;  // 字符到最近一次下标的映射
        int maxLen = 0, start = 0;         // 最大长度与窗口起点
        for (int i = 0; i < (int)s.size(); i++) {
            auto it = charMap.find(s[i]);
            // 如果字符已出现且上次位置在窗口内，起点跳到上次位置的下一位
            if (it != charMap.end() && start <= it->second) {
                start = it->second + 1;
            } else {
                maxLen = max(maxLen, i - start + 1);
            }
            charMap[s[i]] = i;  // 更新字符映射
        }
        return maxLen;
    }
};
