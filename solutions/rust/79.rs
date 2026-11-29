// 79. Word Search
impl Solution {
    // 深度优先搜索：从 (i,j) 出发匹配 word[k]，visited 标记已访问坐标
    fn explore(board: &Vec<Vec<char>>, word: &str, m: usize, n: usize, o: usize,
               i: usize, j: usize, k: usize, visited: &mut Vec<Vec<bool>>) -> bool {
        let dx = [isize::wrapping_neg(1), 0, 1, 0];
        let dy = [0, isize::wrapping_neg(1), 0, 1];
        for d in 0..4 {
            let xi = i as isize + dx[d];
            let yi = j as isize + dy[d];
            if k >= o {
                return true;
            }
            if xi >= 0 && (xi as usize) < m && yi >= 0 && (yi as usize) < n {
                let (x, y) = (xi as usize, yi as usize);
                let wc = word.as_bytes()[k] as char;
                if board[x][y] == wc && !visited[x][y] {
                    visited[x][y] = true;
                    if Self::explore(board, word, m, n, o, x, y, k + 1, visited) {
                        return true;
                    }
                    visited[x][y] = false; // 回溯
                }
            }
        }
        false
    }

    pub fn exist(board: Vec<Vec<char>>, word: String) -> bool {
        let m = board.len();
        let n = if m > 0 { board[0].len() } else { 0 };
        let o = word.len();
        if o == 0 {
            return true;
        }
        let mut visited = vec![vec![false; n]; m];
        let first = word.as_bytes()[0] as char;
        for i in 0..m {
            for j in 0..n {
                if board[i][j] == first {
                    visited[i][j] = true;
                    if Self::explore(&board, &word, m, n, o, i, j, 1, &mut visited) {
                        return true;
                    }
                    visited[i][j] = false;
                }
            }
        }
        false
    }
}
