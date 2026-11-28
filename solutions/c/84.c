// 84. Largest Rectangle in Histogram
#include "common.h"

// 单调栈求柱状图中最大矩形面积
int largestRectangleArea(int* heights, int heightsSize) {
    int n = heightsSize;
    // 末尾追加一个 0，确保栈里的元素最终都被处理
    int* h = (int*)malloc(sizeof(int) * (n + 1));
    for (int i = 0; i < n; i++) h[i] = heights[i];
    h[n] = 0;

    // 单调递增栈，栈底放一个哨兵索引 -1
    int* stack = (int*)malloc(sizeof(int) * (n + 2));
    int top = 0;
    stack[0] = -1;

    int ans = 0;
    for (int i = 0; i <= n; i++) {
        // 当前高度小于栈顶高度时弹出并计算面积
        while (top > 0 && h[i] < h[stack[top]]) {
            int height = h[stack[top--]];
            int width = i - stack[top] - 1;
            if (height * width > ans) ans = height * width;
        }
        stack[++top] = i;
    }

    free(h);
    free(stack);
    return ans;
}
