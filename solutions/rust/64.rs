// 64. Minimum Path Sum
impl Solution {
    pub fn min_path_sum(mut grid: Vec<Vec<i32>>) -> i32 {
        // 原地动态规划累加最小路径和
        let m = grid.len();
        if m == 0 {
            return 0;
        }
        let n = grid[0].len();
        for j in 1..n {
            grid[0][j] += grid[0][j - 1];
        }
        for i in 1..m {
            grid[i][0] += grid[i - 1][0];
        }
        for i in 1..m {
            for j in 1..n {
                grid[i][j] += grid[i - 1][j].min(grid[i][j - 1]);
            }
        }
        grid[m - 1][n - 1]
    }
}
