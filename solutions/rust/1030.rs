// 1030. Matrix Cells in Distance Order
impl Solution {
    // 从 (r0,c0) 做逐层 BFS，天然按曼哈顿距离不递减输出。
    pub fn all_cells_dist_order(r: i32, c: i32, r0: i32, c0: i32) -> Vec<Vec<i32>> {
        let (r, c, r0, c0) = (r as usize, c as usize, r0 as usize, c0 as usize);
        let mut res: Vec<Vec<i32>> = Vec::new();
        let mut seen = vec![vec![false; c]; r];
        let mut bfs: Vec<(usize, usize)> = vec![(r0, c0)];
        seen[r0][c0] = true;

        while !bfs.is_empty() {
            // 当前层加入结果
            for &(i, j) in &bfs {
                res.push(vec![i as i32, j as i32]);
            }
            let mut next: Vec<(usize, usize)> = Vec::new();
            for &(i, j) in &bfs {
                // 与 Python 同序：上、下、右、左
                let mut push = |x: i64, y: i64, next: &mut Vec<(usize, usize)>| {
                    if x >= 0 && x < r as i64 && y >= 0 && y < c as i64 {
                        let (x, y) = (x as usize, y as usize);
                        if !seen[x][y] {
                            seen[x][y] = true;
                            next.push((x, y));
                        }
                    }
                };
                push(i as i64 - 1, j as i64, &mut next);
                push(i as i64 + 1, j as i64, &mut next);
                push(i as i64, j as i64 + 1, &mut next);
                push(i as i64, j as i64 - 1, &mut next);
            }
            bfs = next;
        }
        res
    }
}
