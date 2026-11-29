// 529. Minesweeper
impl Solution {
    // 忠实移植 Python 的 explore 深度优先搜索。visited 用一维 bool 向量记录已访问格子。
    fn explore(i: usize, j: usize, board: &mut Vec<Vec<char>>, m: usize, n: usize,
               visited: &mut Vec<bool>) {
        visited[i * n + j] = true;
        if board[i][j] == 'M' {
            board[i][j] = 'X';                 // 地雷翻开
            return;
        }
        let di = [-1isize, 1, 0, 0, -1, -1, 1, 1];
        let dj = [0isize, 0, -1, 1, -1, 1, 1, -1];
        let mut cnt = 0;
        let mut adj: Vec<(usize, usize)> = Vec::new();
        for d in 0..8 {
            let ni = i as isize + di[d];
            let nj = j as isize + dj[d];
            if ni >= 0 && (ni as usize) < m && nj >= 0 && (nj as usize) < n {
                let (ni, nj) = (ni as usize, nj as usize);
                if board[ni][nj] == 'M' {
                    cnt += 1;
                } else if !visited[ni * n + nj] {
                    adj.push((ni, nj));
                }
            }
        }
        if cnt == 0 {
            board[i][j] = 'B';
            for (a, b) in adj {
                Self::explore(a, b, board, m, n, visited);
            }
        } else {
            board[i][j] = (b'0' as u8 + cnt) as char;
        }
    }

    pub fn update_board(mut board: Vec<Vec<char>>, click: Vec<i32>) -> Vec<Vec<char>> {
        let m = board.len();
        if m == 0 {
            return board;
        }
        let n = board[0].len();
        let mut visited = vec![false; m * n];
        Self::explore(click[0] as usize, click[1] as usize, &mut board, m, n, &mut visited);
        board
    }
}
