// 746. Min Cost Climbing Stairs
package sol

// 动态规划：从第三个台阶起，cost[i] 累加到达该台阶的最小代价（原地更新省空间）。
// 最后返回倒数两个台阶的较小值，因为可从倒数第一或倒数第二跳到顶。
func minCostClimbingStairs(cost []int) int {
    for i := 2; i < len(cost); i++ {
        if cost[i-1] < cost[i-2] {
            cost[i] += cost[i - 1]
        } else {
            cost[i] += cost[i - 2]
        }
    }
    a, b := cost[len(cost)-1], cost[len(cost)-2]
    if a < b {
        return a
    }
    return b
}
