// 84. Largest Rectangle in Histogram
package sol

// 单调栈求柱状图中最大矩形面积
func largestRectangleArea(heights []int) int {
    n := len(heights)
    // 末尾追加一个 0，确保栈里的元素最终都被处理
    heights = append(heights, 0)

    // 单调递增栈，栈底放一个哨兵索引 -1
    stack := []int{-1}
    ans := 0
    for i := 0; i <= n; i++ {
        // 当前高度小于栈顶高度时弹出并计算面积
        for stack[len(stack)-1] != -1 && heights[i] < heights[stack[len(stack)-1]] {
            h := heights[stack[len(stack)-1]]
            stack = stack[:len(stack)-1]
            w := i - stack[len(stack)-1] - 1
            if h*w > ans {
                ans = h * w
            }
        }
        stack = append(stack, i)
    }

    return ans
}
