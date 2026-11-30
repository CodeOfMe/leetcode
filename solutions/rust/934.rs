// 934. Shortest Bridge
impl Solution {
    // 先把第一个岛屿 DFS 染成 -1 并入队，再 BFS 向外扩散直到碰到第二个岛屿。
    fn dfs(grid: &mut Vec<Vec<i32>>, i: usize, j: usize, n: usize, q: &mut Vec<(usize, usize)>) {
        grid[i][j] = -1;
        q.push((i, j));
        let dx = [-1i32, 1, 0, 0];
        let dy = [0i32, 0, -1, 1];
        for k in 0..4 {
            let x = i as i32 + dx[k];
            let y = j as i32 + dy[k];
            if x >= 0 && x < n as i32 && y >= 0 && y < n as i32 {
                if grid[x as usize][y as usize] == 1 {
                    Self::dfs(grid, x as usize, y as usize, n, q);
                }
            }
        }
    }

    pub fn shortest_bridge(mut grid: Vec<Vec<i32>>) -> i32 {
        let n = grid.len();
        let mut q: Vec<(usize, usize)> = Vec::new();
        let mut found = false;
        for i in 0..n {
            if found { break; }
            for j in 0..n {
                if grid[i][j] != 0 { Self::dfs(&mut grid, i, j, n, &mut q); found = true; break; }
            }
        }
        let mut step: i32 = 0;
        let dx = [-1i32, 1, 0, 0];
        let dy = [0i32, 0, -1, 1];
        loop {
            let mut nw: Vec<(usize, usize)> = Vec::new();
            for &(i, j) in &q {
                for k in 0..4 {
                    let x = i as i32 + dx[k];
                    let y = j as i32 + dy[k];
                    if x >= 0 && x < n as i32 && y >= 0 && y < n as i32 {
                        let (ux, uy) = (x as usize, y as usize);
                        if grid[ux][uy] == 1 { return step; }
                        else if grid[ux][uy] == 0 {
                            grid[ux][uy] = -1;
                            nw.push((ux, uy));
                        }
                    }
                }
            }
            step += 1;
            q = nw;
        }
    }
}
