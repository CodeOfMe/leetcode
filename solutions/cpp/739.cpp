// 739. Daily Temperatures
#include "common.h"
class Solution {
public:
    // 单调栈：栈内自顶向下温度递减，栈空或当前温度更高时结算等待天数
    vector<int> dailyTemperatures(vector<int>& T) {
        int n = T.size();
        vector<int> res(n, 0);  // 初始化结果数组，默认为 0
        stack<int> st;          // 单调栈，存下标

        for (int j = 0; j < n; j++) {
            // 当前温度比栈顶高，弹出栈顶并计算其等待天数
            while (!st.empty() && T[st.top()] < T[j]) {
                int i = st.top();
                st.pop();
                res[i] = j - i;  // 计算等待升温天数
            }
            st.push(j);  // 当前下标入栈
        }
        return res;
    }
};
