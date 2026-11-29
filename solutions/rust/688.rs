// 688. Knight Probability in Chessboard
impl Solution {
    // 概率 p 由层数唯一决定（每层除以 8），可用 (i,j,k) 作记忆键
    fn dfs(i: i32, j: i32, p: f64, k: i32, n: i32, kk: i32, memo: &mut Vec<Vec<Vec<f64>>>) -> f64 {
        if i >= 0 && i < n && j >= 0 && j < n && k < kk {
            let mut sm = 0.0;
            let dx = [-1, -2, -2, -1, 1, 2, 2, 1];
            let dy = [-2, -1, 1, 2, 2, 1, -1, -2];
            for d in 0..8 {
                let ni = i + dx[d];
                let nj = j + dy[d];
                let inb = ni >= 0 && ni < n && nj >= 0 && nj < n;
                if inb && memo[ni as usize][nj as usize][k as usize] >= 0.0 {
                    sm += memo[ni as usize][nj as usize][k as usize];
                } else {
                    let val = Self::dfs(ni, nj, p / 8.0, k + 1, n, kk, memo);
                    if inb {
                        memo[ni as usize][nj as usize][k as usize] = val;
                    }
                    sm += val;
                }
            }
            sm
        } else if i >= 0 && i < n && j >= 0 && j < n {
            p
        } else {
            0.0
        }
    }

    pub fn knight_probability(n: i32, k: i32, r: i32, c: i32) -> f64 {
        let mut memo = vec![vec![vec![-1.0; (k + 1) as usize]; n as usize]; n as usize];
        Self::dfs(r, c, 1.0, 0, n, k, &mut memo)
    }
}
