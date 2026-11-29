// 867. Transpose Matrix
impl Solution {
    // 矩阵转置：外层遍历列 j，内层遍历行 i，out[j][i] = a[i][j]
    pub fn transpose(a: Vec<Vec<i32>>) -> Vec<Vec<i32>> {
        let m = a.len();
        let n = a[0].len();
        let mut out = vec![vec![0; m]; n];
        for j in 0..n {
            for i in 0..m {
                out[j][i] = a[i][j];
            }
        }
        out
    }
}
