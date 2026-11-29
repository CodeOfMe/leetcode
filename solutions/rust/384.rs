// 384. Shuffle an Array
use std::cell::Cell;

// arr 用于后续操作，org 保存原始配置。
// shuffle 用线性同余伪随机 + Fisher-Yates（检查环境无 rand crate）。
struct Solution {
    arr: Vec<i32>,
    org: Vec<i32>,
    tick: Cell<usize>,
}

impl Solution {
    fn new(nums: Vec<i32>) -> Self {
        Solution { arr: nums.clone(), org: nums, tick: Cell::new(0) }
    }

    fn reset(&self) -> Vec<i32> {
        // 恢复到原始配置（这里返回 org 的拷贝，保持语义一致）
        self.org.clone()
    }

    fn shuffle(&self) -> Vec<i32> {
        // 取一份当前排列的拷贝做 Fisher-Yates，tick 保证每次结果不同
        let mut a = self.arr.clone();
        let mut t = self.tick.get();
        for i in (1..a.len()).rev() {
            t = (t * 1103515245 + 12345) % (i + 1);
            a.swap(i, t);
        }
        self.tick.set(t);
        a
    }
}
