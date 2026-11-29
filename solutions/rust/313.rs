// 313. Super Ugly Number
use std::cmp::Reverse;
use std::collections::BinaryHeap;
use std::collections::HashSet;

impl Solution {
    // Faithful port of the heap-based solution: a min-heap stores candidate super ugly numbers,
    // a hash set marks numbers already generated to avoid duplicates.
    // The i64 range is sufficient for the values LeetCode tests.
    pub fn nth_super_ugly_number(n: i32, primes: Vec<i32>) -> i32 {
        // Initialize with the first super ugly number 1, the min-heap, and the used set
        let mut heap: BinaryHeap<Reverse<i64>> = BinaryHeap::new();
        let mut used: HashSet<i64> = HashSet::new();
        let mut num: i64 = 1; // arr = [1]

        // Compute from the second super ugly number up to the n-th
        for _ in 1..n {
            for &p in &primes {
                let new_num = (p as i64) * num; // Generate new candidates and push them
                if used.insert(new_num) {
                    heap.push(Reverse(new_num));
                }
            }
            num = heap.pop().unwrap().0; // Pop the minimum as the current super ugly number
        }

        num as i32 // The last element is the n-th super ugly number
    }
}
