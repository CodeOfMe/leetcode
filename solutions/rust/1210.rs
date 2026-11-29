// 1210. Minimum Moves to Reach Target with Rotations
impl Solution {
    // 状态 (i, j, hv)：蛇头在 (i,j)。hv=0 水平（占 (i,j-1),(i,j)），hv=1 竖直（占 (i-1,j),(i,j)）
    // BFS 逐层扩展，记录已访问状态
    pub fn minimum_moves(grid: Vec<Vec<i32>>) -> i32 {
        let n = grid.len();
        let key = |i: usize, j: usize, hv: usize| (i * n + j) * 2 + hv;
        let mut seen = vec![false; n * n * 2];
        let mut q: Vec<(usize, usize, usize)> = vec![(0, 1, 0)]; // 初始：水平，头在 (0,1)
        seen[key(0, 1, 0)] = true;
        let mut steps = 0i32;
        while !q.is_empty() {
            let mut nw: Vec<(usize, usize, usize)> = Vec::new();
            for (i, j, hv) in q {
                // 到达终点且水平
                if i == n - 1 && j == n - 1 && hv == 0 {
                    return steps;
                }
                if hv == 1 {
                    // 竖直：向下平移
                    if i < n - 1 && grid[i + 1][j] == 0 {
                        let k = key(i + 1, j, 1);
                        if !seen[k] {
                            seen[k] = true;
                            nw.push((i + 1, j, 1));
                        }
                    }
                    // 竖直：向右平移 + 旋转成水平
                    if j + 1 < n && grid[i][j + 1] == 0 && grid[i - 1][j + 1] == 0 {
                        let k1 = key(i, j + 1, 1);
                        if !seen[k1] {
                            seen[k1] = true;
                            nw.push((i, j + 1, 1));
                        }
                        let k0 = key(i - 1, j + 1, 0);
                        if !seen[k0] {
                            seen[k0] = true;
                            nw.push((i - 1, j + 1, 0));
                        }
                    }
                } else {
                    // 水平：向右平移
                    if j + 1 < n && grid[i][j + 1] == 0 {
                        let k = key(i, j + 1, 0);
                        if !seen[k] {
                            seen[k] = true;
                            nw.push((i, j + 1, 0));
                        }
                    }
                    // 水平：向下平移 + 旋转成竖直
                    if i + 1 < n && grid[i + 1][j] == 0 && grid[i + 1][j - 1] == 0 {
                        let k0 = key(i + 1, j, 0);
                        if !seen[k0] {
                            seen[k0] = true;
                            nw.push((i + 1, j, 0));
                        }
                        let k1 = key(i + 1, j - 1, 1);
                        if !seen[k1] {
                            seen[k1] = true;
                            nw.push((i + 1, j - 1, 1));
                        }
                    }
                }
            }
            q = nw;
            steps += 1;
        }
        -1
    }
}
