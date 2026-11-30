// 51. N-Queens
impl Solution {
    // 用位掩码回溯，掩码位为 1 表示该位置仍可放置(与原 Python 的写法一致)。
    // left_diag 对应主对角线 i+j，right_diag 对应副对角线 n-1+i-j。
    fn dfs(n: usize, i: usize, mut left_diag: i64, mut right_diag: i64, mut col: i64,
           board: &mut Vec<Vec<char>>, result: &mut Vec<Vec<String>>) {
        if i == n {
            let sol: Vec<String> = board.iter().map(|row| row.iter().collect()).collect();
            result.push(sol);
            return;
        }
        for j in 0..n {
            if (col & (1 << j)) != 0
                && (left_diag & (1 << (i + j))) != 0
                && (right_diag & (1 << (n - 1 + i - j))) != 0 {
                // 放置皇后并把对应位置标记为不可用
                col ^= (1 << j);
                left_diag ^= (1 << (i + j));
                right_diag ^= (1 << (n - 1 + i - j));

                for c in 0..n {
                    board[i][c] = if c == j { 'Q' } else { '.' };
                }
                Self::dfs(n, i + 1, left_diag, right_diag, col, board, result);

                // 回溯
                col ^= (1 << j);
                left_diag ^= (1 << (i + j));
                right_diag ^= (1 << (n - 1 + i - j));
            }
        }
    }

    pub fn solve_n_queens(n: i32) -> Vec<Vec<String>> {
        let n = n as usize;
        let mut result: Vec<Vec<String>> = Vec::new();
        let mut board = vec![vec!['.'; n]; n];
        // 初始所有位置都可用
        Self::dfs(
            n,
            0,
            (1i64 << (2 * n)) - 1,
            (1i64 << (2 * n)) - 1,
            (1i64 << n) - 1,
            &mut board,
            &mut result,
        );
        result
    }
}
