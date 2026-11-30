// 37. Sudoku Solver
use std::collections::HashSet;

impl Solution {
    pub fn solve_sudoku(board: Vec<Vec<char>>) {
        // 原地填充：board 按值传入，改为可变副本后回溯写入
        let mut board = board;
        // 初始化行、列和宫集合，用于存储已填数字；visit 记录待填充位置
        let mut rows: [HashSet<char>; 9] = std::array::from_fn(|_| HashSet::new());
        let mut cols: [HashSet<char>; 9] = std::array::from_fn(|_| HashSet::new());
        let mut triples: [HashSet<char>; 9] = std::array::from_fn(|_| HashSet::new());
        let mut visit: Vec<(usize, usize)> = Vec::new();

        for r in 0..9 {
            for c in 0..9 {
                if board[r][c] != '.' {
                    rows[r].insert(board[r][c]);
                    cols[c].insert(board[r][c]);
                    triples[r / 3 * 3 + c / 3].insert(board[r][c]);
                } else {
                    visit.push((r, c));
                }
            }
        }

        // 直接对 board 做原地回溯填充
        dfs(&mut board, &mut rows, &mut cols, &mut triples, &mut visit);
    }
}

// 深度优先搜索：当没有待填充位置时表示已成功填满整个棋盘
fn dfs(
    board: &mut Vec<Vec<char>>,
    rows: &mut [HashSet<char>; 9],
    cols: &mut [HashSet<char>; 9],
    triples: &mut [HashSet<char>; 9],
    visit: &mut Vec<(usize, usize)>,
) -> bool {
    if visit.is_empty() {
        return true;
    }

    let (r, c) = visit[0];
    let t = r / 3 * 3 + c / 3;

    for d in '1'..='9' {
        // 检查当前数字是否可以填入
        if !rows[r].contains(&d) && !cols[c].contains(&d) && !triples[t].contains(&d) {
            // 填充数字并记录状态
            board[r][c] = d;
            rows[r].insert(d);
            cols[c].insert(d);
            triples[t].insert(d);
            visit.remove(0);

            if dfs(board, rows, cols, triples, visit) {
                // 递归填满成功，直接返回
                return true;
            }

            // 回溯，取消状态修改
            board[r][c] = '.';
            rows[r].remove(&d);
            cols[c].remove(&d);
            triples[t].remove(&d);
            visit.insert(0, (r, c));
        }
    }

    false
}
