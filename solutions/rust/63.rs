// 63. Unique Paths II
impl Solution {
    pub fn unique_paths_with_obstacles(obstacle_grid: Vec<Vec<i32>>) -> i32 {
        let m = obstacle_grid.len();
        if m == 0 || obstacle_grid[0].len() == 0 {
            return 0;
        }
        let n = obstacle_grid[0].len();
        // dp 表，逐格累加
        let mut dp = vec![vec![0i32; n]; m];
        // 初始化起点
        dp[0][0] = if obstacle_grid[0][0] == 0 { 1 } else { 0 };
        // 初始化第一行
        for j in 1..n {
            if obstacle_grid[0][j] == 0 {
                dp[0][j] = dp[0][j - 1];
            }
        }
        // 初始化第一列
        for i in 1..m {
            if obstacle_grid[i][0] == 0 {
                dp[i][0] = dp[i - 1][0];
            }
        }
        // 填充 dp 表
        for i in 1..m {
            for j in 1..n {
                if obstacle_grid[i][j] == 0 {
                    dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
                }
            }
        }
        dp[m - 1][n - 1]
    }
}
