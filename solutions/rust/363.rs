// 363. 矩形区域不超过 K 的最大数值和
use std::collections::BTreeSet;

impl Solution {
    // 列压缩成一维 + 前缀和 + 有序集合(BTreeSet 的 range)，忠实还原 Python 的 bisect 思路
    pub fn max_sum_submatrix(matrix: Vec<Vec<i32>>, k: i32) -> i32 {
        const INF: i64 = 1i64 << 60;
        let rows = matrix.len();
        let cols = matrix[0].len();
        let mut mx_total: i64 = -INF;
        for l in 0..cols {
            let mut dp = vec![0i64; rows];
            for r in l..cols {
                for i in 0..rows {
                    dp[i] += matrix[i][r] as i64;
                }
                // sums 为有序的前缀和集合；INF 作哨兵，等价 Python 的 +inf
                let mut sums: BTreeSet<i64> = BTreeSet::new();
                sums.insert(INF);
                let mut cur: i64 = 0;
                let mut mx: i64 = -INF;
                for i in 0..rows {
                    sums.insert(cur);
                    cur += dp[i];
                    // 取首个 >= cur-k 的前缀和
                    let mut v = INF;
                    if let Some(&x) = sums.range((cur - k as i64)..).next() {
                        v = x;
                    }
                    let cand = if v == INF { -INF } else { cur - v };
                    if cand > mx {
                        mx = cand;
                    }
                }
                if mx > mx_total {
                    mx_total = mx;
                }
            }
        }
        mx_total as i32
    }
}
