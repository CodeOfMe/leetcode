// 1091. Shortest Path in Binary Matrix
use std::collections::HashSet;

impl Solution {
    // 返回从左上角到右下角的最短路径长度（8 方向），如果无解返回 -1
    pub fn shortest_path_binary_matrix(grid: Vec<Vec<i32>>) -> i32 {
        let n = grid.len();
        // 起点为障碍物直接返回 -1
        if grid[0][0] == 1 {
            return -1;
        }
        if n == 1 {
            return 1; // 起点即终点
        }

        let mut bfs: Vec<(usize, usize)> = vec![(0, 0)]; // 初始化 BFS 队列
        let mut cnt = 1i32;                              // 记录路径长度
        let mut seen: HashSet<(usize, usize)> = HashSet::new();
        seen.insert((0, 0));                             // 已访问集合

        let dx = [-1isize, 1, 0, 0, -1, 1, -1, 1];
        let dy = [0isize, 0, -1, 1, -1, 1, 1, -1];

        while !bfs.is_empty() {
            let mut newq: Vec<(usize, usize)> = Vec::new(); // 新的一轮可扩展结点列表
            for (i, j) in bfs {
                for d in 0..8 {
                    let x = i as isize + dx[d];
                    let y = j as isize + dy[d];
                    // 检查新结点的合法性
                    if x >= 0 && x < n as isize && y >= 0 && y < n as isize {
                        let (x, y) = (x as usize, y as usize);
                        if !seen.contains(&(x, y)) && grid[x][y] == 0 {
                            // 如果到达终点，返回路径长度
                            if x == n - 1 && y == n - 1 {
                                return cnt + 1;
                            }
                            newq.push((x, y));
                            seen.insert((x, y)); // 记录已访问
                        }
                    }
                }
            }
            cnt += 1; // 更新步数
            bfs = newq; // 移动到下一轮的可扩展结点列表
        }
        -1 // 未找到路径
    }
}
