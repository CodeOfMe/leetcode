// 519. Random Flip Matrix
use std::cell::Cell;
use std::collections::HashSet;

// 在 n_rows x n_cols 的矩阵中随机返回一个未使用的位置，reset 清空已用集合。
// 忠实还原 Python：反复随机取 (r,c)，直到该位置未被使用（拒绝采样）。
// 检查环境无 rand crate，用线性同余伪随机产生 (r,c)。
struct Solution {
    rows: i32,
    cols: i32,
    used: HashSet<i32>,   // 已用位置编码为 r*cols + c
    tick: Cell<u64>,
}

impl Solution {
    fn new(n_rows: i32, n_cols: i32) -> Self {
        Solution { rows: n_rows, cols: n_cols, used: HashSet::new(), tick: Cell::new(1) }
    }

    fn flip(&mut self) -> Vec<i32> {
        loop {
            // 线性同余伪随机，取行、列
            let t = self.tick.get();
            let t1 = (t.wrapping_mul(1103515245).wrapping_add(12345)) >> 8;
            let t2 = (t1.wrapping_mul(1103515245).wrapping_add(12345)) >> 8;
            self.tick.set(t2);
            let r = (t1 % self.rows as u64) as i32;   // 随机行号（0-based）
            let c = (t2 % self.cols as u64) as i32;   // 随机列号（0-based）
            let code = r * self.cols + c;
            if !self.used.contains(&code) {
                self.used.insert(code);   // 标记为已用
                return vec![r, c];
            }
        }
    }

    fn reset(&mut self) {
        self.used.clear();   // 清空已用集合
    }
}
