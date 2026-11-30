// 945. Minimum Increment to Make Array Unique
use std::collections::{BinaryHeap, HashSet};
use std::cmp::Reverse;

impl Solution {
    // 算法思路：用最小堆按升序处理每个数；used 记录已占用的数；
    // empty 是 [0,80000) 中未被原始数组占用的数（降序存放，末尾即最小可用空位）。
    // 弹出 num 时若未占用则标记；否则从 empty 末尾找一个 >= num 的空位填补，累加移动次数。
    pub fn min_increment_for_unique(a: Vec<i32>) -> i32 {
        if a.is_empty() {
            return 0;
        }
        const MAXV: i32 = 80000;
        let st: HashSet<i32> = a.iter().cloned().collect();
        let mut used: HashSet<i32> = HashSet::new();
        let mut heap: BinaryHeap<Reverse<i32>> = BinaryHeap::new();
        for &v in &a {
            heap.push(Reverse(v));
        }
        // empty：未被原始数组占用的数，降序存放，末尾为最小可用空位
        let mut empty: Vec<i32> = (0..MAXV).filter(|&i| !st.contains(&i)).collect();
        empty.reverse();
        let mut move = 0;
        while let Some(Reverse(num)) = heap.pop() {
            if !used.contains(&num) {
                used.insert(num);
            } else {
                while !empty.is_empty() && *empty.last().unwrap() < num {
                    empty.pop();
                }
                let slot = empty.pop().unwrap();
                move += slot - num;
                heap.push(Reverse(slot));
            }
        }
        move
    }
}
