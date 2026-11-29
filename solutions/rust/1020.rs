// 1020. Number of Enclaves
impl Solution {
    // 先把与边界连通的陆地方块用 DFS 全部置 0，再统计剩余 1 的个数。
    pub fn num_enclaves(mut a: Vec<Vec<i32>>) -> i32 {
        let m = a.len();
        let n = a[0].len();
        // 用显式栈做 DFS，避免闭包借用 self 限制
        let mut stack: Vec<(usize, usize)> = Vec::new();
        for i in 0..m {
            for j in 0..n {
                let on_border = i == 0 || j == 0 || i == m - 1 || j == n - 1;
                if a[i][j] == 1 && on_border {
                    stack.push((i, j));
                    while let Some((x, y)) = stack.pop() {
                        if a[x][y] != 1 {
                            continue;
                        }
                        a[x][y] = 0;
                        if x > 0 {
                            stack.push((x - 1, y));
                        }
                        if x + 1 < m {
                            stack.push((x + 1, y));
                        }
                        if y > 0 {
                            stack.push((x, y - 1));
                        }
                        if y + 1 < n {
                            stack.push((x, y + 1));
                        }
                    }
                }
            }
        }
        let mut sum = 0;
        for row in &a {
            for &v in row {
                sum += v;
            }
        }
        sum
    }
}
