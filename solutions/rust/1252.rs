// 1252. Cells with Odd Values in a Matrix
impl Solution {
    // 统计每行每列被 increment 次数；格子 (i,j) 改 row[i]+col[j] 次，奇数即计数
    pub fn odd_cells(n: i32, m: i32, indices: Vec<Vec<i32>>) -> i32 {
        let mut row = vec![0i32; n as usize];
        let mut col = vec![0i32; m as usize];
        for v in &indices {
            row[v[0] as usize] += 1;
            col[v[1] as usize] += 1;
        }
        let mut ans = 0;
        for i in 0..n as usize {
            for j in 0..m as usize {
                ans += (row[i] + col[j]) % 2;
            }
        }
        ans
    }
}
