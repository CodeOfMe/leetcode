// 84. Largest Rectangle in Histogram
#include "common.h"
class Solution {
public:
    // 单调栈求柱状图中最大矩形面积
    int largestRectangleArea(vector<int>& heights) {
        int n = (int)heights.size();
        // 末尾追加一个 0，确保栈里的元素最终都被处理
        heights.push_back(0);

        // 单调递增栈，栈底放一个哨兵索引 -1
        vector<int> st;
        st.push_back(-1);
        int ans = 0;
        for (int i = 0; i <= n; i++) {
            // 当前高度小于栈顶高度时弹出并计算面积
            while (st.back() != -1 && heights[i] < heights[st.back()]) {
                int h = heights[st.back()];
                st.pop_back();
                int w = i - st.back() - 1;
                ans = max(ans, h * w);
            }
            st.push_back(i);
        }

        heights.pop_back(); // 移除末尾补的 0
        return ans;
    }
};
