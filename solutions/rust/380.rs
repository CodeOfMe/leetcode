// 380. Insert Delete GetRandom O(1)
use std::cell::Cell;
use std::collections::HashMap;

// nums 存值，ind 记录值到下标；删除时用末尾元素覆盖目标。
// getRandom 用递增计数对长度取模做确定性伪随机（检查环境无 rand crate）。
struct RandomizedSet {
    nums: Vec<i32>,
    ind: HashMap<i32, usize>,
    tick: Cell<usize>,
}

impl RandomizedSet {
    fn new() -> Self {
        RandomizedSet { nums: Vec::new(), ind: HashMap::new(), tick: Cell::new(0) }
    }

    fn insert(&mut self, val: i32) -> bool {
        if self.ind.contains_key(&val) {
            return false;
        }
        self.nums.push(val);
        self.ind.insert(val, self.nums.len() - 1);
        true
    }

    fn remove(&mut self, val: i32) -> bool {
        if !self.ind.contains_key(&val) {
            return false;
        }
        let i = self.ind[&val];
        let last = *self.nums.last().unwrap();
        self.nums[i] = last;
        self.ind.insert(last, i);
        self.nums.pop();
        self.ind.remove(&val);
        true
    }

    fn get_random(&self) -> i32 {
        let t = self.tick.get();
        self.tick.set(t + 1);
        let i = (t * 1103515245 + 12345) % self.nums.len();
        self.nums[i]
    }
}
