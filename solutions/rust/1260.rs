// 1260. Shift 2D Grid
impl Solution {
    // 展平成一维，整体右移 k（取模），再按列宽重组
    pub fn shift_grid(grid: Vec<Vec<i32>>, k: i32) -> Vec<Vec<i32>> {
        let m = grid.len();
        let n = grid[0].len();
        let total = (m * n) as i32;
        let k = k % total;
        let mut chain = vec![0i32; total as usize];
        for i in 0..m {
            for j in 0..n {
                chain[i * n + j] = grid[i][j];
            }
        }
        let mut res = vec![vec![0i32; n]; m];
        for i in 0..m {
            for j in 0..n {
                let idx = (i * n + j) as i32;
                let src = ((idx - k + total) % total) as usize;
                res[i][j] = chain[src];
            }
        }
        res
    }
}
