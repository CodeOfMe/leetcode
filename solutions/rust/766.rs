// 766. Toeplitz Matrix
impl Solution {
    // 判断矩阵是否为托普利茨矩阵：每个元素都等于其左上方元素。
    pub fn is_toeplitz_matrix(matrix: Vec<Vec<i32>>) -> bool {
        let m = matrix.len();
        let n = matrix[0].len();
        for i in 1..m {
            for j in 1..n {
                if matrix[i][j] != matrix[i - 1][j - 1] {
                    return false;
                }
            }
        }
        true
    }
}
