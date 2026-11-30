// 994. Rotting Oranges
use std::collections::VecDeque;

impl Solution {
    pub fn oranges_rotting(mut grid: Vec<Vec<i32>>) -> i32 {
        // 多源 BFS 模拟腐烂传播，每轮把相邻新鲜橘子感染，时间 +1。
        let m = grid.len();
        let n = grid[0].len();
        let mut bfs: VecDeque<(usize, usize)> = VecDeque::new();
        for i in 0..m {
            for j in 0..n {
                if grid[i][j] == 2 {
                    bfs.push_back((i, j));
                }
            }
        }

        let mut t = 0i32;
        let dirs = [(-1isize, 0isize), (1, 0), (0, -1), (0, 1)];
        while !bfs.is_empty() {
            let sz = bfs.len();
            let mut cnt = 0;
            for _ in 0..sz {
                let (i, j) = bfs.pop_front().unwrap();
                for (di, dj) in dirs {
                    let xi = i as isize + di;
                    let yj = j as isize + dj;
                    if xi >= 0 && xi < m as isize && yj >= 0 && yj < n as isize {
                        let (x, y) = (xi as usize, yj as usize);
                        if grid[x][y] == 1 {
                            grid[x][y] = 2;
                            bfs.push_back((x, y));
                            cnt += 1;
                        }
                    }
                }
            }
            if cnt > 0 {
                t += 1;
            }
        }

        for i in 0..m {
            for j in 0..n {
                if grid[i][j] == 1 {
                    return -1;
                }
            }
        }
        t
    }
}
