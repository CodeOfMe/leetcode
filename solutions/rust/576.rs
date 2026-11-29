// 576. Out of Boundary Paths
use std::collections::HashMap;

const MOD576: i64 = 1_000_000_007;

impl Solution {
    // 在给定步数内从 (i,j) 出发到达边界的方案数（记忆化搜索）
    fn dfs(m: i32, n: i32, i: i32, j: i32, k: i32, memo: &mut HashMap<(i32, i32, i32), i32>) -> i32 {
        let out = i < 0 || j < 0 || i >= m || j >= n;
        if k >= 0 && out {
            return 1; // 越界且步数未用尽，记一次成功
        }
        if k < 0 {
            return 0; // 步数用尽仍未越界
        }
        if let Some(&v) = memo.get(&(i, j, k)) {
            return v;
        }
        let mut res: i64 = 0;
        res += Self::dfs(m, n, i + 1, j, k - 1, memo) as i64;
        res += Self::dfs(m, n, i - 1, j, k - 1, memo) as i64;
        res += Self::dfs(m, n, i, j + 1, k - 1, memo) as i64;
        res += Self::dfs(m, n, i, j - 1, k - 1, memo) as i64;
        let res = (res % MOD576) as i32;
        memo.insert((i, j, k), res);
        res
    }

    pub fn find_paths(m: i32, n: i32, max_move: i32, start_row: i32, start_col: i32) -> i32 {
        let mut memo: HashMap<(i32, i32, i32), i32> = HashMap::new();
        Self::dfs(m, n, start_row, start_col, max_move, &mut memo)
    }
}
