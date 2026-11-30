// 1005. Largest Sum of Array After K Negations
use std::collections::BinaryHeap;
use std::cmp::Reverse;

impl Solution {
    pub fn largest_sum_after_k_negations(a: Vec<i32>, k: i32) -> i32 {
        // 将列表转换为最小堆（用 Reverse 包装），以便高效地获取最负元素
        let mut heap: BinaryHeap<Reverse<i32>> = a.into_iter().map(Reverse).collect();

        for _ in 0..k {
            let Reverse(val) = heap.pop().unwrap(); // 弹出并处理最负的元素
            heap.push(Reverse(-val));               // 推入其相反数
        }

        // 返回堆中所有元素之和
        heap.into_iter().map(|Reverse(v)| v).sum()
    }
}
