// 125. Valid Palindrome
#include "common.h"

class Solution {
public:
    // 只保留字母与数字并转小写后，判断是否回文
    bool isPalindrome(string s) {
        string t;
        for (char c : s) {
            if (isalnum(c)) t += tolower(c);
        }
        string r = t;
        reverse(r.begin(), r.end());
        return t == r;
    }
};
