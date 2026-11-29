// 892. Surface Area of 3D Shapes
impl Solution {
    pub fn surface_area(grid: Vec<Vec<i32>>) -> i32 {
        let n = grid.len();
        let mut sm: i64 = 0;
        for i in 0..n {
            for j in 0..n {
                let h = grid[i][j];
                if h != 0 {
                    sm += (h * 4 + 2) as i64; // 上下顶底 + 四个侧面
                }
                if i > 0 { sm += -(grid[i - 1][j].min(h) as i64); }
                if j > 0 { sm += -(grid[i][j - 1].min(h) as i64); }
                if i < n - 1 { sm += -(grid[i + 1][j].min(h) as i64); }
                if j < n - 1 { sm += -(grid[i][j + 1].min(h) as i64); }
            }
        }
        sm as i32
    }
}
