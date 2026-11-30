// 239. Sliding Window Maximum
use std::collections::BinaryHeap;
use std::collections::HashMap;

impl Solution {
    pub fn max_sliding_window(nums: Vec<i32>, k: i32) -> Vec<i32> {
        let k = k as usize;
        let mut cnt: HashMap<i32, i32> = HashMap::new(); // 统计元素出现次数
        let mut heap: BinaryHeap<i32> = BinaryHeap::new(); // 最大堆，维护窗口最大值
        let mut res: Vec<i32> = Vec::new();

        for (i, &num) in nums.iter().enumerate() {
            // 当前数入堆，并更新计数
            heap.push(num);
            *cnt.entry(num).or_insert(0) += 1;

            // 懒删除：堆顶若已不在窗口内（计数为 0）则弹出
            while *cnt.get(heap.peek().unwrap()).unwrap_or(&0) == 0 {
                heap.pop();
            }

            if i >= k - 1 {
                // 堆顶即窗口最大值
                res.push(*heap.peek().unwrap());
                // 移出窗口最左元素
                *cnt.entry(nums[i - k + 1]).or_insert(0) -= 1;
            }
        }
        res
    }
}
