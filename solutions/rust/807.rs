// 807. Max Increase to Keep City Skyline
impl Solution {
    pub fn max_increase_keeping_skyline(grid: Vec<Vec<i32>>) -> i32 {
        // 在每个方向天际线不变的前提下，求所有位置可增加高度之和的最大值。
        // 每个位置能到的最大高度是行最大值与列最大值中的较小者。
        let n = grid.len();
        let m = grid[0].len();
        let mx_i: Vec<i32> = grid.iter().map(|row| *row.iter().max().unwrap()).collect();
        let mut mx_j = vec![i32::MIN; m];
        for i in 0..n {
            for j in 0..m {
                if grid[i][j] > mx_j[j] {
                    mx_j[j] = grid[i][j];
                }
            }
        }
        let mut res = 0i32;
        for i in 0..n {
            for j in 0..m {
                res += mx_i[i].min(mx_j[j]) - grid[i][j];
            }
        }
        res
    }
}
