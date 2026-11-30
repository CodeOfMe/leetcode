// 373. Find K Pairs with Smallest Sums
use std::collections::BinaryHeap;
use std::cmp::Reverse;

impl Solution {
    // 最小堆存 (和, i, j)。先把 nums1[i] 配 nums2[0] 入堆，
    // 每次弹最小再推 (i, j+1)，取满 k 对。
    pub fn k_smallest_pairs(nums1: Vec<i32>, nums2: Vec<i32>, k: i32) -> Vec<Vec<i32>> {
        let mut res: Vec<Vec<i32>> = Vec::new();
        if nums1.is_empty() || nums2.is_empty() || k <= 0 {
            return res;
        }
        let n = nums2.len();
        let mut heap: BinaryHeap<Reverse<(i64, usize, usize)>> = BinaryHeap::new();
        for i in 0..nums1.len() {
            heap.push(Reverse((nums1[i] as i64 + nums2[0] as i64, i, 0)));
        }
        let mut cnt = 0;
        while let Some(Reverse((_, i, j))) = heap.pop() {
            if cnt >= k { break; }
            cnt += 1;
            res.push(vec![nums1[i], nums2[j]]);
            if j + 1 < n {
                heap.push(Reverse((nums1[i] as i64 + nums2[j + 1] as i64, i, j + 1)));
            }
        }
        res
    }
}
