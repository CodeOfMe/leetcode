// 289. Game of Life
impl Solution {
    pub fn game_of_life(board: &mut Vec<Vec<i32>>) {
        let m = board.len();
        let n = board[0].len();
        // 创建一个新的矩阵用于存储新的状态
        let mut matrix = vec![vec![0i32; n]; m];
        // 8 个邻居方向
        let dirs = [(-1, 0), (1, 0), (0, -1), (0, 1), (-1, -1), (1, 1), (-1, 1), (1, -1)];

        for i in 0..m {
            for j in 0..n {
                let mut cnt = 0;
                // 计算当前元素周围的存活细胞数量
                for &(dx, dy) in dirs.iter() {
                    let x = i as i32 + dx;
                    let y = j as i32 + dy;
                    if x >= 0 && x < m as i32 && y >= 0 && y < n as i32 && board[x as usize][y as usize] == 1 {
                        cnt += 1;
                    }
                }
                // 活细胞且 2<=cnt<=3 存活；死细胞且 cnt==3 复活
                if (board[i][j] == 1 && (2..=3).contains(&cnt)) || (board[i][j] == 0 && cnt == 3) {
                    matrix[i][j] = 1;
                }
            }
        }
        // 将原矩阵的状态更新为新的状态
        for i in 0..m {
            for j in 0..n {
                board[i][j] = matrix[i][j];
            }
        }
    }
}
