// 861. Score After Flipping Matrix
impl Solution {
    // 计算矩阵的最大可能分数：先把首列翻成全 1，再逐列取多数
    pub fn matrix_score(mut a: Vec<Vec<i32>>) -> i32 {
        // 根据第一列翻转行，使首列全为 1
        for row in a.iter_mut() {
            if row[0] == 0 {
                for num in row.iter_mut() {
                    *num = 1 - *num;
                }
            }
        }
        let m = a.len();
        let n = a[0].len();
        let m_i = m as i32;
        let mut sm = 0i32;
        // 每列取 1 与 0 的多数乘以位权累加
        for c in 0..n {
            let mut cnt = 0;
            for r in 0..m {
                cnt += a[r][c];
            }
            let best = cnt.max(m_i - cnt);
            sm += best * (1 << (n - c - 1));
        }
        sm
    }
}
