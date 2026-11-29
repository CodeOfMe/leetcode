// 381. Insert Delete GetRandom O(1) - Duplicates allowed
use std::cell::Cell;
use std::collections::{HashMap, HashSet};

// arr 存所有元素（含重复），pos 记录每个值对应的下标集合。
// getRandom 用递增计数做确定性伪随机（检查环境无 rand crate）。
struct RandomizedCollection {
    arr: Vec<i32>,
    pos: HashMap<i32, HashSet<usize>>,
    tick: Cell<usize>,
}

impl RandomizedCollection {
    fn new() -> Self {
        RandomizedCollection { arr: Vec::new(), pos: HashMap::new(), tick: Cell::new(0) }
    }

    fn insert(&mut self, val: i32) -> bool {
        let out = !self.pos.contains_key(&val); // 插入前该值是否不存在
        self.arr.push(val);
        self.pos.entry(val).or_insert_with(HashSet::new).insert(self.arr.len() - 1);
        out
    }

    fn remove(&mut self, val: i32) -> bool {
        // x: val 的某个下标；y: 末尾元素
        let x = match self.pos.get(&val).and_then(|s| s.iter().next().copied()) {
            Some(x) => x,
            None => return false,
        };
        let last_idx = self.arr.len() - 1;
        let y = self.arr[last_idx];
        if y != val {
            if let Some(s) = self.pos.get_mut(&val) {
                s.remove(&x);
            }
            if let Some(s) = self.pos.get_mut(&y) {
                s.remove(&last_idx);
                s.insert(x);
            }
            self.arr[x] = y;
        } else {
            if let Some(s) = self.pos.get_mut(&val) {
                s.remove(&last_idx);
            }
        }
        self.arr.pop(); // 移除末尾元素
        let empty = self.pos.get(&val).map_or(false, |s| s.is_empty());
        if empty {
            self.pos.remove(&val);
        }
        true
    }

    fn get_random(&self) -> i32 {
        let t = self.tick.get();
        self.tick.set(t + 1);
        let i = (t * 1103515245 + 12345) % self.arr.len();
        self.arr[i]
    }
}
