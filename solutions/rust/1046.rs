// 1046. Last Stone Weight
impl Solution {
    // 用最大堆模拟不断取两最重石块相减；Rust 的 BinaryHeap 本身是最大堆。
    pub fn last_stone_weight(stones: Vec<i32>) -> i32 {
        let mut pq: std::collections::BinaryHeap<i32> = stones.into_iter().collect();
        while pq.len() > 1 {
            let a = pq.pop().unwrap();
            let b = pq.pop().unwrap();
            pq.push(a - b);
        }
        pq.pop().unwrap_or(0)
    }
}
