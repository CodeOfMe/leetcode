// 741. Cherry Pickup
use std::collections::HashMap;

impl Solution {
    // 两个机器人从 (0,0) 同时走到 (n-1,n-1)，每步各自向右或向下。
    // 用四维记忆化 dp(i1,j1,i2,j2) 还原 Python 的递归搜索。
    fn dfs(grid: &Vec<Vec<i32>>, n: usize, memo: &mut HashMap<(usize, usize, usize, usize), i32>,
           i1: usize, j1: usize, i2: usize, j2: usize) -> i32 {
        // 越界或遇到 -1
        if i1 == n || j1 == n || i2 == n || j2 == n {
            return -1;
        }
        if grid[i1][j1] == -1 || grid[i2][j2] == -1 {
            return -1;
        }
        let key = (i1, j1, i2, j2);
        if let Some(&v) = memo.get(&key) {
            return v;
        }
        // 同时到达终点
        if i1 == n - 1 && i2 == n - 1 && j1 == n - 1 && j2 == n - 1 {
            return grid[n - 1][n - 1];
        }
        // 四种移动取最大
        let mut mx = Self::dfs(grid, n, memo, i1 + 1, j1, i2 + 1, j2);
        for v in [Self::dfs(grid, n, memo, i1 + 1, j1, i2, j2 + 1),
                  Self::dfs(grid, n, memo, i1, j1 + 1, i2 + 1, j2),
                  Self::dfs(grid, n, memo, i1, j1 + 1, i2, j2 + 1)] {
            if v > mx { mx = v; }
        }
        let out = if mx == -1 {
            -1
        } else if i1 == i2 && j1 == j2 {
            mx + grid[i1][j1] // 同格只算一次
        } else {
            mx + grid[i1][j1] + grid[i2][j2]
        };
        memo.insert(key, out);
        out
    }

    pub fn cherry_pickup(grid: Vec<Vec<i32>>) -> i32 {
        let n = grid.len();
        // 右下角为 -1 直接返回 0
        if grid[n - 1][n - 1] == -1 {
            return 0;
        }
        let mut memo: HashMap<(usize, usize, usize, usize), i32> = HashMap::new();
        let ans = Self::dfs(&grid, n, &mut memo, 0, 0, 0, 0);
        if ans > 0 { ans } else { 0 }
    }
}
