// 1190. Reverse Substrings Between Each Pair of Parentheses
#include "common.h"
class Solution {
public:
    // 用栈保存每层字符串片段；遇 ')' 弹出当前层翻转后拼回上一层
    string reverseParentheses(string s) {
        vector<string> stack(1); // 初始化栈，存当前层片段
        for (char c : s) {
            if (c == '(') {
                stack.push_back(""); // 新的空层
            } else if (c == ')') {
                string add = stack.back();
                reverse(add.begin(), add.end()); // 翻转栈顶
                stack.pop_back();
                stack.back() += add;             // 拼回上一层
            } else {
                stack.back() += c; // 普通字符追加到当前层
            }
        }
        return stack.back();
    }
};
