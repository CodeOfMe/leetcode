// 659. Split Array into Consecutive Subsequences
use std::cmp::Reverse;
use std::collections::{BinaryHeap, HashMap};

impl Solution {
    pub fn is_possible(nums: Vec<i32>) -> bool {
        // 忠实移植 Python 堆解法：小顶堆存 (n, l)，last 记录每个数字剩余次数。
        let mut heap: BinaryHeap<Reverse<(i32, i32)>> = BinaryHeap::new();
        let mut last: HashMap<i32, i32> = HashMap::new();
        for &num in &nums {
            *last.entry(num).or_insert(0) += 1;
            if let Some(&Reverse((top_n, _))) = heap.peek() {
                if top_n <= num - 1 {
                    if top_n < num - 1 {
                        return false;
                    }
                    *last.entry(num - 1).or_insert(0) -= 1;
                    let Reverse((n, l)) = heap.pop().unwrap();
                    if l == -1 {
                        heap.push(Reverse((num, -2)));
                    } else {
                        heap.push(Reverse((n + 1, l - 1)));
                    }
                    continue;
                }
            }
            // 堆空或堆顶 n > num-1：进入 Python 的 elif/else 分支
            let prev = *last.get(&(num - 1)).unwrap_or(&0);
            if prev == 0 {
                heap.push(Reverse((num, -1)));
            } else {
                *last.entry(num - 1).or_insert(0) -= 1;
            }
        }
        heap.is_empty()
    }
}
