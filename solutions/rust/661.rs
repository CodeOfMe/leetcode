// 661. Image Smoother
impl Solution {
    // 对每个像素取自身及邻域有效像素的平均值（向下取整）
    pub fn image_smoother(m: Vec<Vec<i32>>) -> Vec<Vec<i32>> {
        let rows = m.len();
        let cols = m[0].len();
        let mut grid = vec![vec![0i32; cols]; rows];
        let dx = [0, -1, 1, 0, 0, -1, -1, 1, 1];
        let dy = [0, 0, 0, -1, 1, -1, 1, 1, -1];
        for i in 0..rows {
            for j in 0..cols {
                let mut sum = 0;
                let mut cnt = 0;
                for t in 0..9 {
                    let ni = i as i32 + dx[t];
                    let nj = j as i32 + dy[t];
                    if ni >= 0 && ni < rows as i32 && nj >= 0 && nj < cols as i32 {
                        sum += m[ni as usize][nj as usize];
                        cnt += 1;
                    }
                }
                grid[i][j] = sum / cnt;
            }
        }
        grid
    }
}
