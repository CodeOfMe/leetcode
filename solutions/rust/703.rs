// 703. Kth Largest Element in a Stream
use std::cmp::Reverse;
use std::collections::BinaryHeap;

// 小顶堆维护前 k 大的元素，堆顶即第 k 大
pub struct KthLargest {
    pool: BinaryHeap<Reverse<i32>>,
    k: usize,
}

impl KthLargest {
    fn new(k: i32, nums: Vec<i32>) -> Self {
        let mut pool = BinaryHeap::new();
        for v in nums {
            pool.push(Reverse(v));
        }
        while pool.len() > k as usize {
            pool.pop();
        }
        KthLargest { pool, k: k as usize }
    }

    fn add(&mut self, val: i32) -> i32 {
        if self.pool.len() < self.k {
            self.pool.push(Reverse(val));
        } else if !self.pool.is_empty() && val > self.pool.peek().unwrap().0 {
            self.pool.pop();
            self.pool.push(Reverse(val));
        }
        self.pool.peek().unwrap().0
    }
}
