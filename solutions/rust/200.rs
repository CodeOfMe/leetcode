// 200. Number of Islands
impl Solution {
    // 计算给定二维网格中岛屿的数量
    pub fn num_islands(grid: Vec<Vec<char>>) -> i32 {
        let n = grid.len();
        if n == 0 {
            return 0;
        }
        let m = grid[0].len();
        let mut g = grid;
        let mut res = 0;

        // 使用深度优先搜索探索岛屿：把访问过的 '1' 标记为 'x'
        // 用显式栈避免递归生命期问题
        fn explore(g: &mut Vec<Vec<char>>, i: usize, j: usize, n: usize, m: usize) {
            let mut stack = vec![(i, j)];
            while let Some((x, y)) = stack.pop() {
                if g[x][y] != '1' {
                    continue;
                }
                g[x][y] = 'x';
                if x > 0 && g[x - 1][y] == '1' {
                    stack.push((x - 1, y));
                }
                if y > 0 && g[x][y - 1] == '1' {
                    stack.push((x, y - 1));
                }
                if x + 1 < n && g[x + 1][y] == '1' {
                    stack.push((x + 1, y));
                }
                if y + 1 < m && g[x][y + 1] == '1' {
                    stack.push((x, y + 1));
                }
            }
        }

        for i in 0..n {
            for j in 0..m {
                if g[i][j] == '1' {
                    explore(&mut g, i, j, n, m);
                    res += 1;
                }
            }
        }
        res
    }
}
