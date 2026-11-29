// 1034. Coloring A Border
fn dfs(
    grid: &Vec<Vec<i32>>,
    out: &mut Vec<Vec<i32>>,
    seen: &mut Vec<Vec<bool>>,
    i: usize,
    j: usize,
    m: usize,
    n: usize,
    tar: i32,
) {
    seen[i][j] = true; // 记录已访问的单元格

    // 非内部点，或四邻颜色不全等于目标颜色，则为边界，先标 0 占位
    let interior = i > 0
        && i < m - 1
        && j > 0
        && j < n - 1
        && grid[i - 1][j] == tar
        && grid[i + 1][j] == tar
        && grid[i][j - 1] == tar
        && grid[i][j + 1] == tar;
    if !interior {
        out[i][j] = 0;
    }

    // 遍历当前单元格的四个方向
    let dx = [(-1i32, 0i32), (1, 0), (0, -1), (0, 1)];
    for (di, dj) in dx.iter() {
        let x = i as i32 + di;
        let y = j as i32 + dj;
        if x >= 0
            && (x as usize) < m
            && y >= 0
            && (y as usize) < n
            && grid[x as usize][y as usize] == tar
            && !seen[x as usize][y as usize]
        {
            dfs(grid, out, seen, x as usize, y as usize, m, n, tar);
        }
    }
}

impl Solution {
    pub fn color_border(grid: Vec<Vec<i32>>, r0: i32, c0: i32, color: i32) -> Vec<Vec<i32>> {
        let m = grid.len();
        let n = grid[0].len();
        let tar = grid[r0 as usize][c0 as usize]; // 目标颜色

        // 克隆原始网格用于着色（原网格全程不修改，判色要用原值）
        let mut out = grid.clone();
        let mut seen = vec![vec![false; n]; m];

        // 从起始点进行深度优先搜索
        dfs(&grid, &mut out, &mut seen, r0 as usize, c0 as usize, m, n, tar);

        // 遍历更新后的矩阵，对边界单元格进行颜色填充
        for i in 0..m {
            for j in 0..n {
                if out[i][j] == 0 {
                    out[i][j] = color;
                }
            }
        }
        out
    }
}
