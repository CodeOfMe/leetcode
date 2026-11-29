// 1219. Path with Maximum Gold
impl Solution {
    // dfs：在当前格 (i,j) 累计值为 value 时继续向四方向搜索
    fn dfs(grid: &Vec<Vec<i32>>, i: usize, j: usize, value: i32,
           dp: &mut Vec<Vec<i32>>, seen: &mut Vec<Vec<bool>>) {
        seen[i][j] = true;                          // 标记当前位置已访问
        if value > dp[i][j] { dp[i][j] = value; }   // 更新当前位置的最大值

        let m = grid.len() as i64;
        let n = grid[0].len() as i64;
        let (ii, jj) = (i as i64, j as i64);
        let dirs = [(-1i64, 0i64), (1, 0), (0, -1), (0, 1)];
        for (dx, dy) in dirs.iter() {
            let (x, y) = (ii + dx, jj + dy);
            if x >= 0 && x < m && y >= 0 && y < n
                && grid[x as usize][y as usize] > 0
                && !seen[x as usize][y as usize]
            {
                Self::dfs(grid, x as usize, y as usize,
                          value + grid[x as usize][y as usize], dp, seen);
            }
        }
        seen[i][j] = false; // 回溯：移除当前节点
    }

    pub fn get_maximum_gold(grid: Vec<Vec<i32>>) -> i32 {
        let m = grid.len();
        let n = grid[0].len();
        let mut dp = vec![vec![0i32; n]; m];
        let mut seen = vec![vec![false; n]; m];

        // 遍历整个网格，寻找起点并进行深度优先搜索
        for i in 0..m {
            for j in 0..n {
                if grid[i][j] != 0 {
                    Self::dfs(&grid, i, j, grid[i][j], &mut dp, &mut seen);
                }
            }
        }

        let mut res = 0;
        for i in 0..m {
            for j in 0..n {
                if dp[i][j] > res { res = dp[i][j]; }
            }
        }
        res
    }
}
