// 803. Bricks Falling When Hit
impl Solution {
    pub fn hit_bricks(grid: Vec<Vec<i32>>, hits: Vec<Vec<i32>>) -> Vec<i32> {
        // 反向处理每次敲击：先移除所有敲击的砖块，从顶行 DFS 标记连通到顶部的砖块，
        // 再逆序逐块放回，统计因此重新连通到顶部的砖块数。
        let mut grid = grid;
        let m = grid.len();
        let n = grid[0].len();
        let mut ret = vec![0i32; hits.len()];

        // 标记每个敲击位置（有的砖被移除变成 0，本来就没有的变成 -1）
        for h in hits.iter() {
            let i = h[0] as usize;
            let j = h[1] as usize;
            grid[i][j] -= 1;
        }

        // 在所有敲击都生效后，从顶行 DFS 标记不会掉落的砖块
        for j in 0..n {
            dfs(&mut grid, m, n, 0, j);
        }

        // 逆序放回每次敲击的砖块，统计新连通的砖块数
        for k in (0..hits.len()).rev() {
            let i = hits[k][0] as usize;
            let j = hits[k][1] as usize;
            grid[i][j] += 1;
            // 仅当放回的是真实砖块且与顶部连通时才计数
            if grid[i][j] == 1 && is_connected(&grid, m, n, i, j) {
                ret[k] = dfs(&mut grid, m, n, i, j) - 1;
            }
        }
        ret
    }
}

/// 从 (i,j) 出发 DFS 标记所有连通砖块为 2，返回标记数量（迭代实现避免栈溢出）。
fn dfs(grid: &mut Vec<Vec<i32>>, m: usize, n: usize, si: usize, sj: usize) -> i32 {
    if !(grid[si][sj] == 1) {
        return 0;
    }
    let mut stack = vec![(si, sj)];
    grid[si][sj] = 2;
    let mut count = 1;
    let dirs = [(1i64, 0i64), (-1i64, 0i64), (0i64, 1i64), (0i64, -1i64)];
    while let Some((i, j)) = stack.pop() {
        for (dx, dy) in dirs.iter() {
            let x = i as i64 + dx;
            let y = j as i64 + dy;
            if x >= 0 && x < m as i64 && y >= 0 && y < n as i64 {
                let (x, y) = (x as usize, y as usize);
                if grid[x][y] == 1 {
                    grid[x][y] = 2;
                    count += 1;
                    stack.push((x, y));
                }
            }
        }
    }
    count
}

/// 判断 (i,j) 是否在顶行，或四邻有已连通(值为 2)的砖块。
fn is_connected(grid: &Vec<Vec<i32>>, m: usize, n: usize, i: usize, j: usize) -> bool {
    if i == 0 {
        return true;
    }
    let dirs = [(1i64, 0i64), (-1i64, 0i64), (0i64, 1i64), (0i64, -1i64)];
    for (dx, dy) in dirs.iter() {
        let x = i as i64 + dx;
        let y = j as i64 + dy;
        if x >= 0 && x < m as i64 && y >= 0 && y < n as i64 {
            if grid[x as usize][y as usize] == 2 {
                return true;
            }
        }
    }
    false
}
