// 1039. Minimum Score Triangulation of Polygon
impl Solution {
    // 区间 DP 自顶向下 + memo，对应 Python 的 memo 字典
    fn dp(a: &[i32], memo: &mut Vec<Vec<i32>>, i: usize, j: usize) -> i32 {
        if memo[i][j] != -1 {
            return memo[i][j];
        }
        let mut best = i32::MAX;
        let mut k = i + 1;
        while k < j {
            let v = Self::dp(a, memo, i, k) + Self::dp(a, memo, k, j) + a[i] * a[j] * a[k];
            if v < best {
                best = v;
            }
            k += 1;
        }
        if best == i32::MAX {
            best = 0;
        }
        memo[i][j] = best;
        best
    }

    pub fn min_score_triangulation(a: Vec<i32>) -> i32 {
        let n = a.len();
        let mut memo = vec![vec![-1; n]; n];
        Self::dp(&a, &mut memo, 0, n - 1)
    }
}
