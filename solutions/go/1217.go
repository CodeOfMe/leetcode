// 1217. Minimum Cost to Move Chips
package sol

// 移动到同奇偶位置成本 0，跨奇偶成本 1；统计奇偶个数取较小者
func minCostToMoveChips(position []int) int {
    odd := 0
    for _, p := range position {
        if p%2 != 0 {
            odd++
        }
    }
    even := len(position) - odd
    if odd < even {
        return odd
    }
    return even
}
