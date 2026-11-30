// 304. Range Sum Query 2D - Immutable
#[allow(dead_code)]
pub struct NumMatrix {
    sums: Vec<Vec<i32>>,
}

impl NumMatrix {
    // 二维前缀和 sums 比原矩阵多一行一列，sum_region O(1) 容斥求矩形和。
    pub fn new(matrix: Vec<Vec<i32>>) -> Self {
        let rows = matrix.len();
        let cols = if rows > 0 { matrix[0].len() } else { 0 };
        let mut sums = vec![vec![0i32; cols + 1]; rows + 1];
        for i in 0..rows {
            for j in 0..cols {
                sums[i + 1][j + 1] =
                    sums[i][j + 1] + sums[i + 1][j] - sums[i][j] + matrix[i][j];
            }
        }
        NumMatrix { sums }
    }

    pub fn sum_region(&self, row1: i32, col1: i32, row2: i32, col2: i32) -> i32 {
        let (r1, c1, r2, c2) =
            (row1 as usize, col1 as usize, row2 as usize, col2 as usize);
        let s = &self.sums;
        s[r2 + 1][c2 + 1] - s[r2 + 1][c1] - s[r1][c2 + 1] + s[r1][c1]
    }
}
