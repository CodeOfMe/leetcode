// 678. Valid Parenthesis String
#include "common.h"
class Solution {
public:
    // 两个栈分别记录左括号与星号下标，最后用星号匹配剩余左括号
    bool checkValidString(string s) {
        stack<int> left, star;
        for (int i = 0; i < (int)s.size(); i++) {
            if (s[i] == '(') left.push(i);
            else if (s[i] == '*') star.push(i);
            else if (!left.empty()) left.pop();
            else if (!star.empty()) star.pop();
            else return false;
        }
        // 星号需在左括号之后才能填补
        while (!left.empty() && !star.empty() && left.top() < star.top()) {
            left.pop(); star.pop();
        }
        return left.empty();
    }
};
