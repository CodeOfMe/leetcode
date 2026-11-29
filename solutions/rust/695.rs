// 695. Max Area of Island
impl Solution {
    // 递归探索陆地并置 0 标记已访问，返回当前岛屿面积
    fn explore(grid: &mut Vec<Vec<i32>>, i: usize, j: usize) -> i32 {
        grid[i][j] = 0;
        let mut area = 1;
        let m = grid.len() as i64;
        let n = grid[0].len() as i64;
        let dx = [-1, 1, 0, 0];
        let dy = [0, 0, -1, 1];
        for d in 0..4 {
            let x = i as i64 + dx[d];
            let y = j as i64 + dy[d];
            if x >= 0 && x < m && y >= 0 && y < n && grid[x as usize][y as usize] == 1 {
                area += Self::explore(grid, x as usize, y as usize);
            }
        }
        area
    }

    pub fn max_area_of_island(mut grid: Vec<Vec<i32>>) -> i32 {
        let mut best = 0;
        let m = grid.len();
        let n = if m > 0 { grid[0].len() } else { 0 };
        for i in 0..m {
            for j in 0..n {
                if grid[i][j] == 1 {
                    best = best.max(Self::explore(&mut grid, i, j));
                }
            }
        }
        best
    }
}
