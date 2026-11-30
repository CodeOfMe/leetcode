// 419. Battleships in a Board
impl Solution {
    // 统计海图上战舰数量：每艘战舰的左上角（其上方和左方都不是 'X'）计一次。
    pub fn count_battleships(board: Vec<Vec<char>>) -> i32 {
        let mut cnt = 0;
        for (i, row) in board.iter().enumerate() {
            for (j, &c) in row.iter().enumerate() {
                // 当前位置是 'X'，且上方和左方都不是 'X'，则是一艘新战舰的起点
                if c == 'X'
                    && (i == 0 || board[i - 1][j] == '.')
                    && (j == 0 || row[j - 1] == '.')
                {
                    cnt += 1;
                }
            }
        }
        cnt
    }
}
