// 240. Search a 2D Matrix II
impl Solution {
    pub fn search_matrix(matrix: Vec<Vec<i32>>, target: i32) -> bool {
        // 只要任意一行包含目标值，矩阵即包含目标值
        matrix.iter().any(|row| row.contains(&target))
    }
}
