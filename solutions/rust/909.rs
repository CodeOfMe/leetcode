// 909. Snakes and Ladders
impl Solution {
    pub fn snakes_and_ladders(board: Vec<Vec<i32>>) -> i32 {
        let n = board.len();
        let nn = n * n;
        // 构建从下往上蛇形展开的线性表示，arr[sq] 给出该格对应的棋盘值
        let mut arr = vec![0i32; nn + 1];
        for i in 0..n {
            let r = n - 1 - i;
            for j in 0..n {
                let col = if i % 2 != 0 { n - 1 - j } else { j };
                arr[i * n + 1 + j] = board[r][col];
            }
        }

        let mut q: Vec<usize> = vec![1];
        let mut seen = vec![false; nn + 1];
        let mut moves = 0;
        while !q.is_empty() {
            let mut nw: Vec<usize> = Vec::new();
            for &sq in &q {
                if sq == nn {
                    return moves as i32;
                }
                for i in 1..=6 {
                    let nx = sq + i;
                    if nx <= nn && !seen[nx] {
                        seen[nx] = true;
                        let nxt = if arr[nx] == -1 { nx } else { arr[nx] as usize };
                        nw.push(nxt);
                    }
                }
            }
            q = nw;
            moves += 1;
        }
        -1
    }
}
