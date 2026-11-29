// 980. Unique Paths III
impl Solution {
    // 深度优先搜索，参数为当前坐标 (i, j) 和已访问过的非障碍格子数量 visited
    fn dfs(grid: &mut Vec<Vec<i32>>, i: usize, j: usize, visited: i32,
           m: usize, n: usize, visit: i32, walks: &mut i32) {
        if grid[i][j] == 2 {
            // 到达终点，检查是否所有非障碍格子都被访问过
            if visited == visit {
                *walks += 1;
            }
            return;
        }
        let dx = [-1isize, 1, 0, 0];
        let dy = [0isize, 0, -1, 1];
        for d in 0..4 {
            let x = i as isize + dx[d];
            let y = j as isize + dy[d];
            // 检查边界和障碍物
            if x >= 0 && x < m as isize && y >= 0 && y < n as isize
                && grid[x as usize][y as usize] != -1 {
                grid[i][j] -= 1; // 标记当前位置为已访问，防止重复访问
                Self::dfs(grid, x as usize, y as usize, visited + 1, m, n, visit, walks);
                grid[i][j] += 1; // 还原现场
            }
        }
    }

    pub fn unique_paths_iii(mut grid: Vec<Vec<i32>>) -> i32 {
        let m = grid.len();
        let n = grid[0].len();
        let obstacles: i32 = grid.iter().flatten()
            .filter(|&&c| c == -1).count() as i32;
        let visit = (m * n) as i32 - obstacles; // 需要访问的非障碍格子数量
        let mut walks = 0;

        // 遍历整个网格，寻找起点并进行深度优先搜索
        let mut start: Option<(usize, usize)> = None;
        for i in 0..m {
            for j in 0..n {
                if grid[i][j] == 1 {
                    start = Some((i, j));
                }
            }
        }
        if let Some((i, j)) = start {
            grid[i][j] -= 1; // 标记起点为已访问
            Self::dfs(&mut grid, i, j, 1, m, n, visit, &mut walks);
        }
        walks
    }
}
