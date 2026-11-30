// 224. Basic Calculator
#include "common.h"

class Solution {
public:
    int calculate(string s) {
        // 栈里既存数字也存操作符，用 pair<isOp, val> 表示
        vector<pair<bool, int>> st;
        auto calc = [](int n2, int op, int n1) { return op == '+' ? n1 + n2 : n1 - n2; };

        int i = 0, num = 0;
        int n = (int)s.size();
        while (i < n) {
            int j = i;
            // 将连续的数字转换为整数并记录位置
            while (j < n && isdigit(s[j])) {
                num = num * 10 + (s[j] - '0');
                j++;
            }

            if (i != j) {
                // 解析了一个数字：若栈非空且前一个字符不是 '('，则合并
                if (!st.empty() && s[i - 1] != '(') {
                    int op = st.back().second; st.pop_back();   // 操作符
                    int n1 = st.back().second; st.pop_back();   // 左操作数
                    st.push_back({false, calc(num, op, n1)});
                } else {
                    st.push_back({false, num});
                }
                num = 0;
                j = j - 1;
            } else if (s[i] == '+' || s[i] == '-') {
                // 遇到加减号，直接压入栈中
                st.push_back({true, s[i]});
            } else if (s[i] == ')' && st.size() > 1) {
                // 遇到右括号：弹出 右操作数 / 操作符 / 左操作数 进行计算
                int n2 = st.back().second; st.pop_back();
                int op = st.back().second; st.pop_back();
                int n1 = st.back().second; st.pop_back();
                st.push_back({false, calc(n2, op, n1)});
            }

            i = j + 1;
        }

        return st.back().second;   // 最终结果在栈顶
    }
};
