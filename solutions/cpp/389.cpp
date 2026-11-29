// 389. Find the Difference
#include "common.h"
class Solution {
public:
    // 统计 t 与 s 的字符计数差，多出来的那个字符计数为 1
    char findTheDifference(string s, string t) {
        vector<int> cnt(256, 0);
        for (char c : t) cnt[(unsigned char)c]++;
        for (char c : s) cnt[(unsigned char)c]--;
        for (int i = 0; i < 256; i++)
            if (cnt[i] > 0) return (char)i;
        return '?';
    }
};
