// 931. Minimum Falling Path Sum
impl Solution {
    // 自第二行起，每个元素累加上一行相邻三格的最小值，最后取末行最小
    pub fn min_falling_path_sum(mut a: Vec<Vec<i32>>) -> i32 {
        let n = a.len();
        for i in 1..n {
            for j in 0..n {
                let lo = if j == 0 { 0 } else { j - 1 }; // max(0, j-1)
                let hi = if j + 1 < n { j + 1 } else { n - 1 };
                let mut mn = a[i - 1][j];
                for k in lo..=hi {
                    if a[i - 1][k] < mn {
                        mn = a[i - 1][k];
                    }
                }
                a[i][j] += mn;
            }
        }
        let mut res = a[n - 1][0];
        for j in 1..n {
            if a[n - 1][j] < res {
                res = a[n - 1][j];
            }
        }
        res
    }
}
