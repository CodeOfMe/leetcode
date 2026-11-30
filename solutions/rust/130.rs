// 130. Surrounded Regions

impl Solution {
    // 深度优先搜索，把与边界 'O' 相连的 'O' 标记为 'S'（Safe）
    fn explore(board: &mut Vec<Vec<char>>, m: usize, n: usize, i: usize, j: usize) {
        board[i][j] = 'S';
        let dx = [isize::wrapping_sub(i as isize, 1), i as isize + 1, i as isize, i as isize];
        let dy = [j as isize, j as isize, isize::wrapping_sub(j as isize, 1), j as isize + 1];
        for k in 0..4 {
            let x = dx[k];
            let y = dy[k];
            if x >= 0 && (x as usize) < m && y >= 0 && (y as usize) < n && board[x as usize][y as usize] == 'O' {
                Self::explore(board, m, n, x as usize, y as usize);
            }
        }
    }

    // 原地修改 board：先把边界相连的 'O' 标成 'S'，剩余 'O' 变 'X'，最后 'S' 还原为 'O'
    pub fn solve(board: &mut Vec<Vec<char>>) {
        let m = board.len();
        let n = if m > 0 { board[0].len() } else { 0 };
        if m == 0 || n == 0 {
            return;
        }

        // 遍历四个边界，把 'O' 及其相连的 'O' 标记为 'S'
        let lim = m.max(n);
        for i in 0..lim {
            if i < m && board[i][0] == 'O' {
                Self::explore(board, m, n, i, 0);
            }
            if i < m && board[i][n - 1] == 'O' {
                Self::explore(board, m, n, i, n - 1);
            }
            if i < n && board[0][i] == 'O' {
                Self::explore(board, m, n, 0, i);
            }
            if i < n && board[m - 1][i] == 'O' {
                Self::explore(board, m, n, m - 1, i);
            }
        }

        // 剩余的 'O' 全部变 'X'，'S' 还原为 'O'
        for i in 0..m {
            for j in 0..n {
                if board[i][j] == 'S' {
                    board[i][j] = 'O';
                } else if board[i][j] == 'O' {
                    board[i][j] = 'X';
                }
            }
        }
    }
}
