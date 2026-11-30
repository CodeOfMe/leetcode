// 463. Island Perimeter
impl Solution {
    pub fn island_perimeter(grid: Vec<Vec<i32>>) -> i32 {
        let m = grid.len();
        let n = grid[0].len();
        let mut used = vec![vec![false; n]; m];
        let mut res = 0;
        // DFS（用显式栈避免闭包借用冲突）：每块陆地先加 4，遇到相邻陆地各减 1 条共享边
        for i in 0..m {
            for j in 0..n {
                if grid[i][j] == 1 && !used[i][j] {
                    let mut stack = vec![(i, j)];
                    while let Some((x, y)) = stack.pop() {
                        if used[x][y] {
                            continue;
                        }
                        used[x][y] = true;
                        res += 4;
                        let dx = [1isize, -1, 0, 0];
                        let dy = [0isize, 0, 1, -1];
                        for d in 0..4 {
                            let nx = x as isize + dx[d];
                            let ny = y as isize + dy[d];
                            if nx >= 0 && nx < m as isize && ny >= 0 && ny < n as isize
                                && grid[nx as usize][ny as usize] == 1
                            {
                                res -= 1;
                                if !used[nx as usize][ny as usize] {
                                    stack.push((nx as usize, ny as usize));
                                }
                            }
                        }
                    }
                }
            }
        }
        res
    }
}
