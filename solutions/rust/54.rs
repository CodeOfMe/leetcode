// 54. Spiral Matrix
// 递归 DFS 模拟螺旋遍历，seen 记录已访问格子
fn spiral_dfs(
    mat: &Vec<Vec<i32>>,
    seen: &mut Vec<Vec<bool>>,
    res: &mut Vec<i32>,
    i: usize,
    j: usize,
    d: char,
) {
    let m = mat.len() as i64;
    let n = mat[0].len() as i64;
    seen[i][j] = true;
    res.push(mat[i][j]);
    let (i, j) = (i as i64, j as i64);

    match d {
        'r' => {
            // 右
            if j + 1 < n && !seen[i as usize][(j + 1) as usize] {
                spiral_dfs(mat, seen, res, i as usize, (j + 1) as usize, d);
            } else if i + 1 < m && !seen[(i + 1) as usize][j as usize] {
                // 下
                spiral_dfs(mat, seen, res, (i + 1) as usize, j as usize, 'd');
            }
        }
        'd' => {
            // 下
            if i + 1 < m && !seen[(i + 1) as usize][j as usize] {
                spiral_dfs(mat, seen, res, (i + 1) as usize, j as usize, d);
            } else if j - 1 >= 0 && !seen[i as usize][(j - 1) as usize] {
                // 左
                spiral_dfs(mat, seen, res, i as usize, (j - 1) as usize, 'l');
            }
        }
        'l' => {
            // 左
            if j - 1 >= 0 && !seen[i as usize][(j - 1) as usize] {
                spiral_dfs(mat, seen, res, i as usize, (j - 1) as usize, d);
            } else if i - 1 >= 0 && !seen[(i - 1) as usize][j as usize] {
                // 上
                spiral_dfs(mat, seen, res, (i - 1) as usize, j as usize, 'u');
            }
        }
        _ => {
            // 上
            if i - 1 >= 0 && !seen[(i - 1) as usize][j as usize] {
                spiral_dfs(mat, seen, res, (i - 1) as usize, j as usize, d);
            } else if j + 1 < n && !seen[i as usize][(j + 1) as usize] {
                spiral_dfs(mat, seen, res, i as usize, (j + 1) as usize, 'r');
            }
        }
    }
}

impl Solution {
    pub fn spiral_order(matrix: Vec<Vec<i32>>) -> Vec<i32> {
        let mut res = Vec::new();
        if matrix.is_empty() {
            return res;
        }
        let m = matrix.len();
        let n = matrix[0].len();
        let mut seen = vec![vec![false; n]; m];
        // 从 (0,0) 开始，初始方向为右
        spiral_dfs(&matrix, &mut seen, &mut res, 0, 0, 'r');
        res
    }
}
