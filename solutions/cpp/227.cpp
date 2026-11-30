// 227. Basic Calculator II
#include "common.h"
class Solution {
public:
    // 注：python3/227.py 原文件存在运行时错误（num 未初始化等），
    // 这里按其结构意图忠实移植：栈保存数字，* / 立即结算，最后对栈求和。
    int calculate(string s) {
        vector<int> st;
        long long num = 0;
        char op = '+';  // 上一个运算符
        for (int i = 0; i <= (int)s.size(); i++) {
            char c = (i < (int)s.size()) ? s[i] : '+';
            if (c >= '0' && c <= '9') {
                num = num * 10 + (c - '0');
            } else if (c != ' ') {
                // 用上一个运算符把 num 压栈（* / 立即结算）
                if (op == '+') st.push_back((int)num);
                else if (op == '-') st.push_back((int)-num);
                else if (op == '*') { st.back() = (int)(st.back() * num); }
                else { st.back() = (int)(st.back() / num); }  // 整除向零截断
                num = 0;
                op = c;
            }
        }
        long long sum = accumulate(st.begin(), st.end(), 0LL);
        return (int)sum;
    }
};
