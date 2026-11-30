// 324. 摆动排序 II
use std::collections::BinaryHeap;

impl Solution {
    // 用大顶堆：先把所有元素放入大顶堆，然后交替填充奇数索引和偶数索引
    pub fn wiggle_sort(nums: &mut Vec<i32>) {
        // 构建大顶堆（Rust 的 BinaryHeap 默认就是大顶堆）
        let mut heap: BinaryHeap<i32> = nums.iter().cloned().collect();

        // 交替填充奇数索引位置（1, 3, 5...），每次弹出最大值
        let mut i = 1;
        while i < nums.len() {
            nums[i] = heap.pop().unwrap();
            i += 2;
        }
        // 交替填充偶数索引位置（0, 2, 4...），每次弹出最大值
        let mut i = 0;
        while i < nums.len() {
            nums[i] = heap.pop().unwrap();
            i += 2;
        }
    }
}
