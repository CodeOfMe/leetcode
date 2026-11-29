// 387. First Unique Character in a String
#include "common.h"
class Solution {
public:
    // 统计每个字符出现次数，第二次遍历找第一个计数为 1 的索引
    int firstUniqChar(string s) {
        vector<int> cnt(256, 0);
        for (char c : s) cnt[(unsigned char)c]++;
        for (int i = 0; i < (int)s.size(); i++)
            if (cnt[(unsigned char)s[i]] == 1) return i;
        return -1;
    }
};
