// 417. Pacific Atlantic Water Flow
impl Solution {
    // 从太平洋/大西洋边界出发做 DFS：水能从某格流向海洋，当且仅当存在一条非递减路径通向边界。
    // pac/atl 分别记录能流入太平洋/大西洋的格子，交集即为答案。
    fn explore(heights: &Vec<Vec<i32>>, ocean: &mut Vec<Vec<bool>>, m: usize, n: usize, si: usize, sj: usize) {
        // 用显式栈做 DFS，避免递归带来的借用问题
        let mut stack = vec![(si, sj)];
        ocean[si][sj] = true;
        while let Some((i, j)) = stack.pop() {
            let cur = heights[i][j];
            // 上
            if i > 0 && !ocean[i - 1][j] && heights[i - 1][j] >= cur {
                ocean[i - 1][j] = true;
                stack.push((i - 1, j));
            }
            // 下
            if i + 1 < m && !ocean[i + 1][j] && heights[i + 1][j] >= cur {
                ocean[i + 1][j] = true;
                stack.push((i + 1, j));
            }
            // 左
            if j > 0 && !ocean[i][j - 1] && heights[i][j - 1] >= cur {
                ocean[i][j - 1] = true;
                stack.push((i, j - 1));
            }
            // 右
            if j + 1 < n && !ocean[i][j + 1] && heights[i][j + 1] >= cur {
                ocean[i][j + 1] = true;
                stack.push((i, j + 1));
            }
        }
    }

    pub fn pacific_atlantic(heights: Vec<Vec<i32>>) -> Vec<Vec<i32>> {
        let m = heights.len();
        if m == 0 || heights[0].is_empty() {
            return vec![];
        }
        let n = heights[0].len();

        let mut pac = vec![vec![false; n]; m];
        let mut atl = vec![vec![false; n]; m];

        // 从边界出发标记可达海洋的格子
        for i in 0..m {
            if !pac[i][0] {
                Self::explore(&heights, &mut pac, m, n, i, 0); // 左边界（太平洋）
            }
            if !atl[m - 1][i] {
                Self::explore(&heights, &mut atl, m, n, m - 1, i); // 下边界（大西洋）
            }
        }
        for j in 0..n {
            if !pac[0][j] {
                Self::explore(&heights, &mut pac, m, n, 0, j); // 上边界（太平洋）
            }
            if !atl[j][n - 1] {
                Self::explore(&heights, &mut atl, m, n, j, n - 1); // 右边界（大西洋）
            }
        }

        let mut res = Vec::new();
        for i in 0..m {
            for j in 0..n {
                if pac[i][j] && atl[i][j] {
                    res.push(vec![i as i32, j as i32]);
                }
            }
        }
        res
    }
}
