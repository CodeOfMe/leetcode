// 36. Valid Sudoku
use std::collections::HashSet;

impl Solution {
    // 检查给定的数独是否有效
    pub fn is_valid_sudoku(board: Vec<Vec<char>>) -> bool {
        // 行、列、宫各自的数字集合
        let mut rows: [HashSet<char>; 9] = std::array::from_fn(|_| HashSet::new());
        let mut cols: [HashSet<char>; 9] = std::array::from_fn(|_| HashSet::new());
        let mut triples: [HashSet<char>; 9] = std::array::from_fn(|_| HashSet::new());

        // 遍历每一行和每一列，检查每个数字是否出现重复
        for i in 0..9 {
            for j in 0..9 {
                let c = board[i][j];
                if c != '.' {
                    // 该数字若已在当前行、列或子方块中出现过则无效
                    if !rows[i].insert(c) || !cols[j].insert(c) || !triples[i / 3 * 3 + j / 3].insert(c) {
                        return false;
                    }
                }
            }
        }
        // 所有检查通过，数独有效
        true
    }
}
