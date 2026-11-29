// 1162. As Far from Land as Possible
impl Solution {
    // 多源 BFS：q 为当前层(编码 i*n+j)，逐层向外扩散，与 Python 一致
    pub fn max_distance(grid: Vec<Vec<i32>>) -> i32 {
        let n = grid.len();
        let mut g = grid;
        let mut q: Vec<i32> = Vec::new();
        for i in 0..n {
            for j in 0..n {
                if g[i][j] == 1 {
                    q.push((i * n + j) as i32);
                }
            }
        }
        let mut d = -1;
        let dirs = [(-1, 0), (1, 0), (0, -1), (0, 1)];
        while !q.is_empty() && q.len() != n * n {
            let mut Q: Vec<i32> = Vec::new();
            for &cur in &q {
                let i = (cur as usize) / n;
                let j = (cur as usize) % n;
                for &(dx, dy) in &dirs {
                    let x = i as i32 + dx;
                    let y = j as i32 + dy;
                    if x >= 0 && (x as usize) < n && y >= 0 && (y as usize) < n && g[x as usize][y as usize] == 0 {
                        g[x as usize][y as usize] = 1;
                        Q.push(x * n as i32 + y);
                    }
                }
            }
            q = Q;
            d += 1;
        }
        d
    }
}
