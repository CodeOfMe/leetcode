// 794. Valid Tic-Tac-Toe State
impl Solution {
    // 检查给定玩家 player 是否有胜利位置（行、列、对角线）
    fn check_win_positions(board: &Vec<String>, player: char) -> bool {
        let at = |i: usize, j: usize| board[i].chars().nth(j).unwrap();
        for i in 0..3 {
            if at(i, 0) == player && at(i, 1) == player && at(i, 2) == player {
                return true;
            }
        }
        for i in 0..3 {
            if at(0, i) == player && at(1, i) == player && at(2, i) == player {
                return true;
            }
        }
        if (at(0, 0) == player && at(1, 1) == player && at(2, 2) == player)
            || (at(0, 2) == player && at(1, 1) == player && at(2, 0) == player)
        {
            return true;
        }
        false
    }

    // 判断井字棋棋盘是否是一个合法的对局状态
    pub fn valid_tic_tac_toe(board: Vec<String>) -> bool {
        let at = |i: usize, j: usize| board[i].chars().nth(j).unwrap();
        let mut x_count = 0;
        let mut o_count = 0;
        for i in 0..3 {
            for j in 0..3 {
                match at(i, j) {
                    'X' => x_count += 1,
                    'O' => o_count += 1,
                    _ => {}
                }
            }
        }

        // 棋子数量必须合理：O 不多于 X，X 至多多 1
        if o_count > x_count || x_count - o_count > 1 {
            return false;
        }

        // 胜利条件必须合理：不能双方都赢
        if Self::check_win_positions(&board, 'O') {
            if Self::check_win_positions(&board, 'X') {
                return false;
            }
            return o_count == x_count;
        }
        if Self::check_win_positions(&board, 'X') && x_count != o_count + 1 {
            return false;
        }
        true
    }
}
