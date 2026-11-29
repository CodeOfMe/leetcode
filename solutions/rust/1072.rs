// 1072. Flip Columns For Maximum Number of Equal Rows
impl Solution {
    // 计算在矩阵中通过翻转列操作可以使得相同的最大行数
    pub fn max_equal_rows_after_flips(matrix: Vec<Vec<i32>>) -> i32 {
        let mut res = 0;
        // 遍历每一行
        for row in &matrix {
            // 获取当前行的反向序列
            let inv: Vec<i32> = row.iter().map(|&v| 1 - v).collect();
            // 检查当前行及其反转行在矩阵中出现的次数，并更新最大值
            let cnt = matrix.iter()
                .filter(|r| *r == row || *r == &inv)
                .count();
            res = res.max(cnt as i32);
        }
        res as i32
    }
}
