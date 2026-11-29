// 1090. Largest Values From Labels
use std::collections::{BinaryHeap, HashMap};

impl Solution {
    // 用最大堆按 value 贪心选取，忠实还原 Python 的堆解法。
    pub fn largest_vals_from_labels(values: Vec<i32>, labels: Vec<i32>, num_wanted: i32, use_limit: i32) -> i32 {
        let mut cnt: HashMap<i32, i32> = HashMap::new(); // 记录每个标签的使用次数

        // 构建最大堆（按 value），堆元素为 (value, label)
        let mut heap = BinaryHeap::new();
        for i in 0..values.len() {
            heap.push((values[i], labels[i]));
        }

        let mut used = 0;
        let mut sm = 0; // 使用次数和总和
        // 当剩余想要的数量大于零且堆中还有元素时
        while used < num_wanted {
            let (a, b) = match heap.pop() {
                Some(e) => e,
                None => break, // 堆中还有元素
            };
            // 检查该标签是否已达到限制
            if *cnt.entry(b).or_insert(0) < use_limit {
                sm += a; // 更新总和
                used += 1; // 增加使用次数
                *cnt.get_mut(&b).unwrap() += 1; // 标记此标签已被使用一次
            }
        }
        sm
    }
}
