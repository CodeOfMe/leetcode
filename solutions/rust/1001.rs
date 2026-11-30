// 1001. Grid Illumination
use std::collections::{HashMap, HashSet};

impl Solution {
    pub fn grid_illumination(n: i32, lamps: Vec<Vec<i32>>, queries: Vec<Vec<i32>>) -> Vec<i32> {
        // 初始化灯的状态集合和方向计数器
        let mut lamps_on: HashSet<(i32, i32)> = HashSet::new();
        let mut rows_on: HashMap<i32, i32> = HashMap::new();
        let mut cols_on: HashMap<i32, i32> = HashMap::new();
        let mut diag_tlbr: HashMap<i32, i32> = HashMap::new(); // 主对角线：c - r
        let mut diag_bltr: HashMap<i32, i32> = HashMap::new(); // 副对角线：c + r - N

        // 将所有开启的灯的位置加入集合，并更新方向计数器
        for p in &lamps {
            let (r, c) = (p[0], p[1]);
            if !lamps_on.insert((r, c)) {
                continue; // 去重，避免重复计数
            }
            *rows_on.entry(r).or_insert(0) += 1;
            *cols_on.entry(c).or_insert(0) += 1;
            *diag_tlbr.entry(c - r).or_insert(0) += 1;
            *diag_bltr.entry(c + r - n).or_insert(0) += 1;
        }

        let mut result: Vec<i32> = Vec::new();
        let dr = [0, 0, 0, -1, -1, -1, 1, 1, 1];
        let dc = [0, -1, 1, 0, -1, 1, 0, -1, 1];
        // 对每个查询位置进行检查
        for q in &queries {
            let (r, c) = (q[0], q[1]);
            let lit = *rows_on.get(&r).unwrap_or(&0) > 0
                || *cols_on.get(&c).unwrap_or(&0) > 0
                || *diag_tlbr.get(&(c - r)).unwrap_or(&0) > 0
                || *diag_bltr.get(&(c + r - n)).unwrap_or(&0) > 0;
            result.push(if lit { 1 } else { 0 });

            // 检查周围（含自身）九宫格内的灯并熄灭、更新状态
            for k in 0..9 {
                let nr = r + dr[k];
                let nc = c + dc[k];
                if lamps_on.remove(&(nr, nc)) {
                    *rows_on.entry(nr).or_insert(0) -= 1;
                    *cols_on.entry(nc).or_insert(0) -= 1;
                    *diag_tlbr.entry(nc - nr).or_insert(0) -= 1;
                    *diag_bltr.entry(nc + nr - n).or_insert(0) -= 1;
                }
            }
        }
        result
    }
}
