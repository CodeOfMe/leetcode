// 956. Tallest Billboard
use std::collections::HashMap;

impl Solution {
    pub fn tallest_billboard(rods: Vec<i32>) -> i32 {
        let mut dp: HashMap<i32, i32> = HashMap::new(); // 差值 d -> 较高一侧高度
        dp.insert(0, 0);
        for &x in &rods {
            let temp: HashMap<i32, i32> = dp.clone();  // 快照遍历
            for (d, h) in temp {
                // 同侧叠加：差值增大为 d+x
                let e = dp.entry(d + x).or_insert(0);
                if h > *e { *e = h; }
                // 短的一侧 + x：差值变 abs(d-x)，较长侧高度增加 min(d,x)
                let d2 = (d - x).abs();
                let nv = h + d.min(x);
                let e = dp.entry(d2).or_insert(0);
                if nv > *e { *e = nv; }
            }
        }
        dp.get(&0).copied().unwrap_or(0)
    }
}
