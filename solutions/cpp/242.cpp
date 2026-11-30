// 242. Valid Anagram
#include "common.h"
class Solution {
public:
    bool isAnagram(string s, string t) {
        // 直接比较排序后的字符串是否相等
        sort(s.begin(), s.end());
        sort(t.begin(), t.end());
        return s == t;
    }
};
