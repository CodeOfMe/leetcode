// 782. Transform to Chessboard
impl Solution {
    // 最少移动把棋盘变成标准国际象棋排列，无法完成返回 -1
    pub fn moves_to_chessboard(b: Vec<Vec<i32>>) -> i32 {
        let n = b.len();

        // 检查对角线元素：任意 2x2 的异或必须为 0，否则不满足要求
        for i in 0..n {
            for j in 0..n {
                if (b[0][0] ^ b[i][0] ^ b[0][j] ^ b[i][j]) != 0 {
                    return -1;
                }
            }
        }

        // 第 0 行与第 0 列的棋子数都必须在 [n/2, (n+1)/2] 内
        let row_sum: i32 = b[0].iter().sum();
        let col_sum: i32 = (0..n).map(|i| b[i][0]).sum();
        if row_sum < (n / 2) as i32 || row_sum > ((n + 1) / 2) as i32 {
            return -1;
        }
        if col_sum < (n / 2) as i32 || col_sum > ((n + 1) / 2) as i32 {
            return -1;
        }

        // 统计第 0 行、第 0 列中已符合标准排列 (值 == i%2) 的元素个数
        let mut col = 0;
        let mut row = 0;
        for i in 0..n {
            if b[0][i] == (i % 2) as i32 {
                col += 1;
            }
        }
        for i in 0..n {
            if b[i][0] == (i % 2) as i32 {
                row += 1;
            }
        }

        if n % 2 == 1 {
            // 奇数：col/row 必须与 n 同奇偶，否则翻转到另一侧
            if col % 2 == 1 {
                col = n - col;
            }
            if row % 2 == 1 {
                row = n - row;
            }
        } else {
            // 偶数：两种标准排列取更省的一侧
            col = (n - col).min(col);
            row = (n - row).min(row);
        }
        ((col + row) / 2) as i32
    }
}
