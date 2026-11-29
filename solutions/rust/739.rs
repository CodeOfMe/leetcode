// 739. Daily Temperatures
use std::cmp::Reverse;
use std::collections::BinaryHeap;

impl Solution {
    pub fn daily_temperatures(temperatures: Vec<i32>) -> Vec<i32> {
        let n = temperatures.len();
        // 初始化结果数组，默认全 0
        let mut res = vec![0i32; n];
        // 初始化最小堆（按温度取最小）
        let mut heap: BinaryHeap<Reverse<(i32, usize)>> = BinaryHeap::new();

        for (j, &t) in temperatures.iter().enumerate() {
            // 当堆顶温度小于当前温度时弹出
            while let Some(&Reverse((top, i))) = heap.peek() {
                if top < t {
                    heap.pop();
                    // 计算等待升温天数
                    res[i] = j as i32 - i as i32;
                } else {
                    break;
                }
            }
            // 将当前温度及索引压入堆中
            heap.push(Reverse((t, j)));
        }
        res
    }
}
