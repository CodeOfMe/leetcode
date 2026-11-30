// 939. Minimum Area Rectangle
use std::collections::HashMap;

impl Solution {
    pub fn min_area_rect(points: Vec<Vec<i32>>) -> i32 {
        // seen: base(y) -> (y -> 上一次出现的横坐标 x)
        let mut seen: HashMap<i32, HashMap<i32, i32>> = HashMap::new();
        let mut pts = points.clone();
        pts.sort_unstable();          // 按 x,y 排序便于处理
        let mut res: i64 = -1;        // -1 表示尚未找到（等价 inf）
        let mut base_x = -1;
        let mut bases: Vec<i32> = Vec::new();
        for p in pts {
            let (x, y) = (p[0], p[1]);
            if x != base_x {
                base_x = x;
                bases.clear();
            }
            for idx in 0..bases.len() {
                let base = bases[idx];
                let m = seen.entry(base).or_insert_with(HashMap::new);
                if let Some(&px) = m.get(&y) {
                    let area = (x - px) as i64 * (y - base) as i64;
                    if res < 0 || area < res { res = area; }
                }
                m.insert(y, x);       // 记录基线 y 的横坐标
            }
            bases.push(y);
        }
        if res < 0 { 0 } else { res as i32 }
    }
}
