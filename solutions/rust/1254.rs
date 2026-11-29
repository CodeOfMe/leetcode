// 1254. Number of Closed Islands
impl Solution {
    // DFS 标记访问（置 -1）；触及边界则非封闭
    fn dfs(grid: &mut Vec<Vec<i32>>, m: usize, n: usize, i: usize, j: usize) -> bool {
        grid[i][j] = -1;
        let mut ret = true;
        let ox = [-1isize, 1, 0, 0];
        let oy = [0isize, 0, -1, 1];
        for d in 0..4 {
            let x = (i as isize) + ox[d];
            let y = (j as isize) + oy[d];
            if x >= 0 && (x as usize) < m && y >= 0 && (y as usize) < n {
                let (xi, yi) = (x as usize, y as usize);
                if grid[xi][yi] == 0 {
                    ret = Self::dfs(grid, m, n, xi, yi) && ret;
                }
            } else {
                ret = false;
            }
        }
        ret
    }

    pub fn closed_island(mut grid: Vec<Vec<i32>>) -> i32 {
        let m = grid.len();
        let n = grid[0].len();
        let mut ans = 0;
        for i in 0..m {
            for j in 0..n {
                if grid[i][j] == 0 && Self::dfs(&mut grid, m, n, i, j) {
                    ans += 1;
                }
            }
        }
        ans
    }
}
