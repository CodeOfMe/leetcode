// 32. Longest Valid Parentheses
#include "common.h"
class Solution {
public:
    // 栈存索引：右括号匹配成功则出栈，否则入栈当前索引；最后加哨兵算相邻间隔
    int longestValidParentheses(string s) {
        vector<int> stack;
        for (int i = 0; i < (int)s.size(); i++) {
            if (s[i] == ')' && !stack.empty() && s[stack.back()] == '(') {
                stack.pop_back(); // 匹配成功，出栈
            } else {
                stack.push_back(i); // 入栈当前索引或左括号
            }
        }

        // 在栈中添加哨兵 -1 和字符串长度，方便计算间隔
        vector<int> full;
        full.push_back(-1);
        for (int x : stack) full.push_back(x);
        full.push_back((int)s.size());

        int mx = 0;
        for (int i = 0; i + 1 < (int)full.size(); i++)
            mx = max(mx, full[i + 1] - full[i] - 1);

        return full.size() > 2 ? mx : (int)s.size();
    }
};
