// 986. Interval List Intersections
// Interval 题面类型，shim 未定义，故在此最小定义
pub struct Interval {
    pub start: i32,
    pub end: i32,
}

impl Solution {
    pub fn interval_intersection(a: Vec<Interval>, b: Vec<Interval>) -> Vec<Interval> {
        let mut res = Vec::new();
        let (mut i, mut j) = (0usize, 0usize);
        // 双指针遍历两个有序区间列表
        while i < a.len() && j < b.len() {
            let s = a[i].start.max(b[j].start);
            let e = a[i].end.min(b[j].end);
            if s <= e {
                // 有交集才加入
                res.push(Interval { start: s, end: e });
            }
            // 谁的右端点小谁后移；相等时两个都后移
            if a[i].end < b[j].end {
                i += 1;
            } else if a[i].end == b[j].end {
                i += 1;
                j += 1;
            } else {
                j += 1;
            }
        }
        res
    }
}
