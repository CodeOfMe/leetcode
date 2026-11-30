// 398. Random Pick Index
use std::cell::Cell;
use std::collections::HashMap;

// 用字典存储每个数字及其出现过的下标集合，pick 时从目标值的下标集合里随机选一个。
// 检查环境没有 rand crate，用递增计数做确定性伪随机（同 380 的做法）。
struct RandomPickIndex {
    indexes: HashMap<i32, Vec<i32>>,
    tick: Cell<usize>,
}

impl RandomPickIndex {
    fn new(nums: Vec<i32>) -> Self {
        let mut indexes: HashMap<i32, Vec<i32>> = HashMap::new();
        for (i, num) in nums.iter().enumerate() {
            indexes.entry(*num).or_default().push(i as i32); // 记录当前下标
        }
        RandomPickIndex { indexes, tick: Cell::new(0) }
    }

    fn pick(&self, target: i32) -> i32 {
        let v = &self.indexes[&target];
        let t = self.tick.get();
        self.tick.set(t + 1);
        v[t.wrapping_mul(1103515245).wrapping_add(12345) % v.len()]
    }
}
