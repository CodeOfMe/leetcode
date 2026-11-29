// 856. Score of Parentheses
#include "common.h"

class Solution {
public:
    // 栈解法：遇左括号压 0，遇右括号弹栈计算子式分数
    int scoreOfParentheses(string s) {
        stack<int> st;
        int res = 0;
        for (char c : s) {
            if (c == '(') {
                st.push(0);   // 对应其右括号的分值先设 0
            } else {
                // add = 2 * pop or 1（pop 为 0 时取 1）
                int add = 2 * st.top(); st.pop();
                if (add == 0) add = 1;
                if (!st.empty()) {
                    int t = st.top(); st.pop();
                    st.push(t + add);
                } else {
                    res += add;
                }
            }
        }
        return res;
    }
};
