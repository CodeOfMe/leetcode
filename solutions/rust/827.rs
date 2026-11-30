// 827. Making A Large Island
use std::collections::HashSet;

impl Solution {
    // 先给每个岛屿编号并统计面积（DFS 迭代避免深递归），再对每个水格尝试填成陆地，
    // 合并其相邻的不同岛屿面积 +1，取最大。
    pub fn largest_island(grid: Vec<Vec<i32>>) -> i32 {
        let n = grid.len();
        let mut lab = vec![vec![0i32; n]; n];
        let mut cnt = vec![0i32; n * n + 2];
        let dx = [-1, 0, 1, 0];
        let dy = [0, -1, 0, 1];

        let mut curr = 0i32;
        for i in 0..n {
            for j in 0..n {
                if grid[i][j] == 1 && lab[i][j] == 0 {
                    curr += 1;
                    let mut stk: Vec<(usize, usize)> = vec![(i, j)];
                    lab[i][j] = curr;
                    while let Some((x, y)) = stk.pop() {
                        cnt[curr as usize] += 1;
                        for d in 0..4 {
                            let nx = x as i32 + dx[d];
                            let ny = y as i32 + dy[d];
                            if nx >= 0 && nx < n as i32 && ny >= 0 && ny < n as i32 {
                                let (nx, ny) = (nx as usize, ny as usize);
                                if grid[nx][ny] == 1 && lab[nx][ny] == 0 {
                                    lab[nx][ny] = curr;
                                    stk.push((nx, ny));
                                }
                            }
                        }
                    }
                }
            }
        }

        let mut res = 0i32;
        for i in 0..n {
            for j in 0..n {
                if grid[i][j] == 1 {
                    res = res.max(cnt[lab[i][j] as usize]);
                } else {
                    let mut adj: HashSet<i32> = HashSet::new();
                    for d in 0..4 {
                        let nx = i as i32 + dx[d];
                        let ny = j as i32 + dy[d];
                        if nx >= 0 && nx < n as i32 && ny >= 0 && ny < n as i32 {
                            let (nx, ny) = (nx as usize, ny as usize);
                            if grid[nx][ny] == 1 {
                                adj.insert(lab[nx][ny]);
                            }
                        }
                    }
                    let mut sum = 1i32;
                    for &id in &adj {
                        sum += cnt[id as usize];
                    }
                    res = res.max(sum);
                }
            }
        }
        res
    }
}
