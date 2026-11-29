// 73. Set Matrix Zeroes
impl Solution {
    pub fn set_zeroes(matrix: &mut Vec<Vec<i32>>) {
        // 记录含 0 的行与列，再统一置零
        let m = matrix.len();
        if m == 0 {
            return;
        }
        let n = matrix[0].len();
        let mut zr = vec![false; m];
        let mut zc = vec![false; n];
        for i in 0..m {
            for j in 0..n {
                if matrix[i][j] == 0 {
                    zr[i] = true;
                    zc[j] = true;
                }
            }
        }
        for i in 0..m {
            for j in 0..n {
                if zr[i] || zc[j] {
                    matrix[i][j] = 0;
                }
            }
        }
    }
}
