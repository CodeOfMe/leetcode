// 150. Evaluate Reverse Polish Notation
#include "common.h"

class Solution {
public:
    // 使用栈来处理逆波兰表达式
    int evalRPN(vector<string>& tokens) {
        stack<int> st;
        for (const string& token : tokens) {
            if (token != "+" && token != "-" && token != "*" && token != "/") {
                st.push(stoi(token));
            } else {
                // 弹出两个数进行运算
                int num2 = st.top(); st.pop();
                int num1 = st.top(); st.pop();
                int last = 0;
                if (token == "+") last = num1 + num2;
                else if (token == "-") last = num1 - num2;
                else if (token == "*") last = num1 * num2;
                else if (token == "/") last = num1 / num2;  // C++ 整除即向零截断
                st.push(last);
            }
        }
        return st.top();
    }
};
