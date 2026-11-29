// 542. 01 Matrix
impl Solution {
    // 忠实移植 Python 的双向两次扫描 DP。Python 用 float("inf")，这里用足够大的 BIG。
    pub fn update_matrix(mut matrix: Vec<Vec<i32>>) -> Vec<Vec<i32>> {
        let m = matrix.len();
        if m == 0 {
            return matrix;
        }
        let n = matrix[0].len();
        const BIG: i32 = 1000000;
        // 第一遍：非零设为 BIG，比较上方与左方
        for i in 0..m {
            for j in 0..n {
                if matrix[i][j] != 0 {
                    matrix[i][j] = BIG;
                    if i > 0 && matrix[i - 1][j] + 1 < matrix[i][j] {
                        matrix[i][j] = matrix[i - 1][j] + 1;
                    }
                    if j > 0 && matrix[i][j - 1] + 1 < matrix[i][j] {
                        matrix[i][j] = matrix[i][j - 1] + 1;
                    }
                }
            }
        }
        // 第二遍：比较下方与右方
        let mut i = m;
        while i > 0 {
            i -= 1;
            let mut j = n;
            while j > 0 {
                j -= 1;
                if matrix[i][j] != 0 {
                    if i + 1 < m && matrix[i + 1][j] + 1 < matrix[i][j] {
                        matrix[i][j] = matrix[i + 1][j] + 1;
                    }
                    if j + 1 < n && matrix[i][j + 1] + 1 < matrix[i][j] {
                        matrix[i][j] = matrix[i][j + 1] + 1;
                    }
                }
            }
        }
        matrix
    }
}
