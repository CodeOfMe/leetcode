// 746. Min Cost Climbing Stairs
impl Solution {
    pub fn min_cost_climbing_stairs(mut cost: Vec<i32>) -> i32 {
        // 动态规划：从第三个台阶起，cost[i] 累加到达该台阶的最小代价（原地更新省空间）
        for i in 2..cost.len() {
            cost[i] += cost[i - 1].min(cost[i - 2]);
        }
        // 返回倒数两个台阶的较小值
        let n = cost.len();
        cost[n - 1].min(cost[n - 2])
    }
}
