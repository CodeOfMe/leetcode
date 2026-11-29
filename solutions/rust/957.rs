// 957. Prison Cells After N Days
use std::collections::HashMap;

impl Solution {
    fn to_vec(mask: i32, n: usize) -> Vec<i32> {
        (0..n).map(|i| (mask >> i) & 1).collect()
    }

    pub fn prison_after_n_days(cells: Vec<i32>, n: i32) -> Vec<i32> {
        let len = cells.len();
        let mut cur = 0i32;                    // 位掩码表示当天状态
        for i in 0..len {
            if cells[i] != 0 { cur |= 1 << i; }
        }
        let mut day_of: HashMap<i32, i32> = HashMap::new(); // 状态 -> 天数
        let mut state: HashMap<i32, i32> = HashMap::new();  // 天数 -> 状态
        let mut day = 0i32;
        while !day_of.contains_key(&cur) {
            day_of.insert(cur, day);
            state.insert(day, cur);
            if day == n { return Self::to_vec(cur, len); }
            day += 1;
            let mut nxt = 0i32;                // 两端恒 0，内部看两侧
            for i in 1..len.saturating_sub(1) {
                let a = (cur >> (i - 1)) & 1;
                let b = (cur >> (i + 1)) & 1;
                if a == b { nxt |= 1 << i; }
            }
            cur = nxt;
        }
        let start = day_of[&cur];
        let period = day - start;
        let target = start + (n - start) % period;
        Self::to_vec(state[&target], len)
    }
}
