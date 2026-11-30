// 391. Perfect Rectangle
use std::collections::HashMap;

impl Solution {
    // 用哈希表统计每个角点出现次数（key = y 高位拼 x）。完全覆盖时，
    // 最终只应剩四个外角各出现一次，其余内点出现 2 或 4 次，且总面积等于大矩形面积。
    pub fn is_rectangle_cover(rectangles: Vec<Vec<i32>>) -> bool {
        let key = |x: i32, y: i32| -> i64 {
            ((y as i64) << 32) | ((x as u32) as i64)
        };
        let mut cnt: HashMap<i64, i32> = HashMap::new();
        let (mut x1, mut y1, mut x2, mut y2) = (i64::MAX, i64::MAX, i64::MIN, i64::MIN);
        let mut area: i64 = 0;
        for r in &rectangles {
            let (a, b, c, d) = (r[0] as i64, r[1] as i64, r[2] as i64, r[3] as i64);
            *cnt.entry(key(a as i32, b as i32)).or_insert(0) += 1;
            *cnt.entry(key(a as i32, d as i32)).or_insert(0) += 1;
            *cnt.entry(key(c as i32, d as i32)).or_insert(0) += 1;
            *cnt.entry(key(c as i32, b as i32)).or_insert(0) += 1;
            x1 = x1.min(a);
            y1 = y1.min(b);
            x2 = x2.max(c);
            y2 = y2.max(d);
            area += (c - a) * (d - b);
        }
        let corners = [
            key(x1 as i32, y1 as i32),
            key(x1 as i32, y2 as i32),
            key(x2 as i32, y2 as i32),
            key(x2 as i32, y1 as i32),
        ];
        for k in corners {
            if cnt.get(&k).copied().unwrap_or(0) != 1 {
                return false;
            }
            cnt.remove(&k);
        }
        for &v in cnt.values() {
            if v != 2 && v != 4 {
                return false;
            }
        }
        area == (x2 - x1) * (y2 - y1)
    }
}
