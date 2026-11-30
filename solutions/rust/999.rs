// 999. 可用的捕捉 (Available Captures for Rook)
impl Solution {
    // 计算棋盘上车(R)能吃掉的兵(p)数量
    pub fn num_rook_captures(board: Vec<Vec<char>>) -> i32 {
        let mut res = 0;
        for i in 0..8 {
            for j in 0..8 {
                if board[i][j] == 'R' {
                    // 向上检查
                    let mut x = i as i32 - 1;
                    while x >= 0 {
                        let c = board[x as usize][j];
                        if c == 'B' || c == 'p' { if c == 'p' { res += 1; } break; }
                        x -= 1;
                    }
                    // 向下检查
                    let mut x = i + 1;
                    while x < 8 {
                        let c = board[x][j];
                        if c == 'B' || c == 'p' { if c == 'p' { res += 1; } break; }
                        x += 1;
                    }
                    // 向左检查
                    let mut y = j as i32 - 1;
                    while y >= 0 {
                        let c = board[i][y as usize];
                        if c == 'B' || c == 'p' { if c == 'p' { res += 1; } break; }
                        y -= 1;
                    }
                    // 向右检查
                    let mut y = j + 1;
                    while y < 8 {
                        let c = board[i][y];
                        if c == 'B' || c == 'p' { if c == 'p' { res += 1; } break; }
                        y += 1;
                    }
                }
            }
        }
        res
    }
}
