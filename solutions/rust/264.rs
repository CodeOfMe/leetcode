// 264. Ugly Number II
use std::collections::{BinaryHeap, HashSet};
use std::cmp::Reverse;

impl Solution {
    pub fn nth_ugly_number(n: i32) -> i32 {
        // 用最小堆 + 去重集合逐个生成丑数，返回第 n 个
        let mut arr: Vec<i64> = Vec::new();
        let mut heap: BinaryHeap<Reverse<i64>> = BinaryHeap::new();
        let mut used: HashSet<i64> = HashSet::new();
        heap.push(Reverse(1));
        used.insert(1);

        for _ in 0..n {
            // 从堆中弹出最小的丑数
            let Reverse(num) = heap.pop().unwrap();
            arr.push(num);

            // 对于每个可能的因数（2、3、5），生成新的候选丑数并加入堆和已使用集合
            for p in [2i64, 3, 5] {
                let cand = p * num;
                if !used.contains(&cand) {
                    heap.push(Reverse(cand));
                    used.insert(cand);
                }
            }
        }

        // 返回第 n 个丑数
        *arr.last().unwrap() as i32
    }
}
