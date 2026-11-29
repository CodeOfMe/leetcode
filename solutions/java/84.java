// 84. Largest Rectangle in Histogram
import java.util.*;
class Solution {
    // 单调栈求柱状图中最大矩形面积
    public int largestRectangleArea(int[] heights) {
        int n = heights.length;
        // 把原数组当成长度 n+1，末尾视为 0，确保栈里的元素最终都被处理
        // 单调递增栈，栈底放一个哨兵索引 -1
        Deque<Integer> stack = new ArrayDeque<>();
        stack.push(-1);
        int ans = 0;
        for (int i = 0; i <= n; i++) {
            int cur = (i == n) ? 0 : heights[i];
            // 当前高度小于栈顶高度时弹出并计算面积
            while (stack.peek() != -1 && cur < heights[stack.peek()]) {
                int h = heights[stack.pop()];
                int w = i - stack.peek() - 1;
                ans = Math.max(ans, h * w);
            }
            stack.push(i);
        }
        return ans;
    }
}
