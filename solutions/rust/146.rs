// 146. LRU 缓存
// 用哈希表存键值, 用双端队列维护访问顺序: 队首最久未使用, 队尾最近使用。
use std::collections::{HashMap, VecDeque};

pub struct LRUCache {
    cap: i32,
    map: HashMap<i32, i32>,
    order: VecDeque<i32>,
}

impl LRUCache {
    pub fn new(capacity: i32) -> Self {
        LRUCache {
            cap: capacity,
            map: HashMap::new(),
            order: VecDeque::new(),
        }
    }

    pub fn get(&mut self, key: i32) -> i32 {
        match self.map.get(&key) {
            Some(&v) => {
                // 命中后把该键移到队尾 (最近使用)
                self.order.retain(|&k| k != key);
                self.order.push_back(key);
                v
            }
            None => -1,
        }
    }

    pub fn put(&mut self, key: i32, value: i32) {
        self.order.retain(|&k| k != key);
        self.order.push_back(key);
        self.map.insert(key, value);
        // 超容量则淘汰队首最久未使用的键
        if self.map.len() as i32 > self.cap {
            if let Some(old) = self.order.pop_front() {
                self.map.remove(&old);
            }
        }
    }
}
