// 9. Palindrome Number
#include "common.h"
class Solution {
public:
    bool isPalindrome(int x) {
        // 转成字符串，与反转后的字符串比较
        string s = to_string(x);
        string r(s.rbegin(), s.rend());
        return s == r;
    }
};
