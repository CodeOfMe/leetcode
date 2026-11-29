// 840. Magic Squares In Grid
use std::collections::HashSet;

impl Solution {
    pub fn num_magic_squares_inside(grid: Vec<Vec<i32>>) -> i32 {
        let mut res = 0;
        let r = grid.len();
        let c = if r > 0 { grid[0].len() } else { 0 };
        for i in 0..r.saturating_sub(2) {
            for j in 0..c.saturating_sub(2) {
                let s0 = grid[i][j] + grid[i][j + 1] + grid[i][j + 2];
                let s1 = grid[i + 1][j] + grid[i + 1][j + 1] + grid[i + 1][j + 2];
                let s2 = grid[i + 2][j] + grid[i + 2][j + 1] + grid[i + 2][j + 2];
                let c0 = grid[i][j] + grid[i + 1][j] + grid[i + 2][j];
                let c1 = grid[i][j + 1] + grid[i + 1][j + 1] + grid[i + 2][j + 1];
                let c2 = grid[i][j + 2] + grid[i + 1][j + 2] + grid[i + 2][j + 2];
                let d1 = grid[i][j] + grid[i + 1][j + 1] + grid[i + 2][j + 2];
                let d2 = grid[i + 2][j] + grid[i + 1][j + 1] + grid[i][j + 2];
                if s0 == s1 && s1 == s2 && s2 == c0 && c0 == c1 && c1 == c2 && c2 == d1 && d1 == d2 {
                    // 数字必须是 1..9 各出现一次
                    let mut seen: HashSet<i32> = HashSet::new();
                    let mut ok = true;
                    for a in 0..3 {
                        for b in 0..3 {
                            let v = grid[i + a][j + b];
                            if v < 1 || v > 9 || seen.contains(&v) {
                                ok = false;
                            } else {
                                seen.insert(v);
                            }
                        }
                    }
                    if ok && seen.len() == 9 {
                        res += 1;
                    }
                }
            }
        }
        res
    }
}
