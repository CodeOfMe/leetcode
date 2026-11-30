// 329. 矩阵中的最长递增路径
impl Solution {
    // 深度优先搜索：计算从 (i,j) 出发的最长递增路径长度，结果写入 dp
    fn dfs(i: usize, j: usize, matrix: &Vec<Vec<i32>>, dp: &mut Vec<Vec<i32>>) -> i32 {
        if dp[i][j] == 0 {
            let mut best = 1;
            let m = matrix.len() as i64;
            let n = matrix[0].len() as i64;
            let dirs = [(-1i64, 0i64), (1, 0), (0, -1), (0, 1)];
            for (dx, dy) in dirs {
                let x = i as i64 + dx;
                let y = j as i64 + dy;
                if x >= 0 && x < m && y >= 0 && y < n
                    && matrix[x as usize][y as usize] > matrix[i][j]
                {
                    let cand = 1 + Self::dfs(x as usize, y as usize, matrix, dp);
                    if cand > best {
                        best = cand;
                    }
                }
            }
            dp[i][j] = best;
        }
        dp[i][j]
    }

    pub fn longest_increasing_path(matrix: Vec<Vec<i32>>) -> i32 {
        let m = matrix.len();
        if m == 0 {
            return 0;
        }
        let n = matrix[0].len();
        if n == 0 {
            return 0;
        }
        // dp 数组，记录每个位置的最长递增路径长度，0 表示未计算
        let mut dp = vec![vec![0i32; n]; m];
        let mut res = 0;
        for i in 0..m {
            for j in 0..n {
                res = res.max(Self::dfs(i, j, &matrix, &mut dp));
            }
        }
        res
    }
}
