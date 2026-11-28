// 42. Trapping Rain Water
package sol

func trap(height []int) int {
    // 先用 left 记录每个位置左侧最高墙的高度，再反向遍历统计储水量
    n := len(height)
    left := make([]int, n)
    res, l := 0, 0
    for i := 0; i < n; i++ {
        left[i] = l
        if height[i] > l {
            l = height[i]
        }
    }
    r := 0
    for i := n - 1; i >= 0; i-- {
        roof := left[i]
        if r < roof {
            roof = r
        }
        if roof > height[i] {
            res += roof - height[i]
        }
        if height[i] > r {
            r = height[i]
        }
    }
    return res
}
