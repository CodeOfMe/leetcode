// 1139. Largest 1-Bordered Square
impl Solution {
    pub fn largest1_bordered_square(a: Vec<Vec<i32>>) -> i32 {
        let m = a.len();
        let n = a[0].len();
        // top[i][j]: 上方连续 1 的数量；left[i][j]: 左方连续 1 的数量
        let mut top = a.clone();
        let mut left = a.clone();
        for i in 0..m {
            for j in 0..n {
                if a[i][j] != 0 {
                    if i > 0 {
                        top[i][j] = top[i - 1][j] + 1;
                    }
                    if j > 0 {
                        left[i][j] = left[i][j - 1] + 1;
                    }
                }
            }
        }
        // 倒序枚举边长 r，检查四条边是否都 >= r
        for r in (1..=m.min(n)).rev() {
            for i in 0..=m - r {
                for j in 0..=n - r {
                    let mn = top[i + r - 1][j]
                        .min(top[i + r - 1][j + r - 1])
                        .min(left[i][j + r - 1])
                        .min(left[i + r - 1][j + r - 1]);
                    if mn >= r as i32 {
                        return (r * r) as i32;
                    }
                }
            }
        }
        0
    }
}
