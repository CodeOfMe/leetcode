// 48. Rotate Image
impl Solution {
    pub fn rotate(matrix: &mut Vec<Vec<i32>>) {
        // 顺时针旋转 90 度：等价于先转置，再左右翻转每一行。
        // 原 Python: matrix[:] = [[row[i] for row in matrix[::-1]] ...]
        let n = matrix.len();
        // 转置
        for i in 0..n {
            for j in i + 1..n {
                let t = matrix[i][j];
                matrix[i][j] = matrix[j][i];
                matrix[j][i] = t;
            }
        }
        // 每行水平翻转
        for i in 0..n {
            matrix[i].reverse();
        }
    }
}
