// 959. Regions Cut By Slashes
impl Solution {
    fn dfs(
        i: i32,
        j: i32,
        k: usize,
        n: usize,
        mat: &mut Vec<Vec<[i32; 4]>>,
        g: &Vec<String>,
        cnt: i32,
    ) {
        if i < 0 || i >= n as i32 || j < 0 || j >= n as i32 || mat[i as usize][j as usize][k] != 0 {
            return;
        }
        let ch = g[i as usize].as_bytes()[j as usize];
        if ch == b'\\' {
            // 反斜杠：0,3 与 1,2 分组
            mat[i as usize][j as usize] = [cnt; 4];
            if k == 1 || k == 2 {
                Self::dfs(i, j + 1, 3, n, mat, g, cnt);
                Self::dfs(i + 1, j, 0, n, mat, g, cnt);
            } else {
                Self::dfs(i - 1, j, 2, n, mat, g, cnt);
                Self::dfs(i, j - 1, 1, n, mat, g, cnt);
            }
        } else if ch == b'/' {
            // 正斜杠：方向组合相反
            mat[i as usize][j as usize] = [cnt; 4];
            if k == 0 || k == 3 {
                Self::dfs(i, j + 1, 3, n, mat, g, cnt);
                Self::dfs(i + 1, j, 0, n, mat, g, cnt);
            } else {
                Self::dfs(i - 1, j, 2, n, mat, g, cnt);
                Self::dfs(i, j - 1, 1, n, mat, g, cnt);
            }
        } else {
            // 空格：四块连通
            mat[i as usize][j as usize] = [cnt; 4];
            Self::dfs(i - 1, j, 2, n, mat, g, cnt);
            Self::dfs(i, j + 1, 3, n, mat, g, cnt);
            Self::dfs(i + 1, j, 0, n, mat, g, cnt);
            Self::dfs(i, j - 1, 1, n, mat, g, cnt);
        }
    }

    pub fn regions_by_slashes(grid: Vec<String>) -> i32 {
        let n = grid.len();
        let mut mat: Vec<Vec<[i32; 4]>> = vec![vec![[0i32; 4]; n]; n];
        let mut cnt = 0i32;
        for i in 0..n {
            for j in 0..n {
                for k in 0..4 {
                    if mat[i][j][k] == 0 {
                        cnt += 1;
                        Self::dfs(i as i32, j as i32, k, n, &mut mat, &grid, cnt);
                    }
                }
            }
        }
        cnt
    }
}
