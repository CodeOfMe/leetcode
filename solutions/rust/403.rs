// 403. Frog Jump
use std::collections::{HashMap, HashSet};

impl Solution {
    // 记忆化搜索：dfs(unit,last) 表示当前在 unit、上次跳 last 步，能否跳到终点。
    // 尝试 last-1、last、last+1 三种步长（须 >0 且落点在石头上）。起点必须是 1。
    fn dfs(
        stone: &HashSet<i32>,
        target: i32,
        unit: i32,
        last: i32,
        memo: &mut HashMap<(i32, i32), bool>,
    ) -> bool {
        if unit == target {
            return true;
        }
        if let Some(&v) = memo.get(&(unit, last)) {
            return v;
        }
        let mut res = false;
        for d in [-1, 0, 1] {
            let step = last + d;
            if step > 0 && stone.contains(&(unit + step)) {
                if Self::dfs(stone, target, unit + step, step, memo) {
                    res = true;
                    break;
                }
            }
        }
        memo.insert((unit, last), res);
        res
    }

    pub fn can_cross(stones: Vec<i32>) -> bool {
        if stones.is_empty() {
            return false;
        }
        let stone: HashSet<i32> = stones.iter().cloned().collect();
        if !stone.contains(&1) {
            return false;
        }
        let target = *stones.last().unwrap();
        let mut memo: HashMap<(i32, i32), bool> = HashMap::new();
        Self::dfs(&stone, target, 1, 1, &mut memo)
    }
}
