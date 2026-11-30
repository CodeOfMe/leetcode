// 218. The Skyline Problem
use std::collections::BinaryHeap;
use std::cmp::Reverse;

impl Solution {
    // 事件法：开始事件 (L,-H,R)，结束事件 (R,0,0)，按 (x,negH) 排序，最小堆维护当前最高楼。
    pub fn get_skyline(buildings: Vec<Vec<i32>>) -> Vec<Vec<i32>> {
        let mut events: Vec<(i64, i64, i64)> = Vec::new();
        for b in &buildings {
            events.push((b[0] as i64, -(b[2] as i64), b[1] as i64));
        }
        for b in &buildings {
            events.push((b[1] as i64, 0, 0));
        }
        // Python tuple 排序：先 x 再 negH
        events.sort();

        let mut res: Vec<Vec<i32>> = Vec::new();
        // 最小堆按 (negH, R)（Reverse 实现小顶堆），堆顶是当前最高（negH 最小）
        let mut hp: BinaryHeap<Reverse<(i64, i64)>> = BinaryHeap::new();
        hp.push(Reverse((0, i64::MAX))); // 哨兵
        let mut last_h: i64 = 0; // res[-1][1] 初值
        for (x, neg_h, r) in events {
            while x >= hp.peek().unwrap().0.1 {
                hp.pop();
            }
            if neg_h != 0 {
                hp.push(Reverse((neg_h, r)));
            }
            let top_neg = hp.peek().unwrap().0.0;
            if last_h + top_neg != 0 {
                res.push(vec![x as i32, (-top_neg) as i32]);
                last_h = -top_neg;
            }
        }
        res
    }
}
