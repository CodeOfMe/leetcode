// 677. Map Sum Pairs
use std::collections::HashMap;

// 用一个哈希表保存 key->val；sum 时遍历所有 key 比较前缀。
pub struct MapSum {
    dic: HashMap<String, i32>,
}

impl MapSum {
    fn new() -> Self {
        MapSum { dic: HashMap::new() }
    }

    fn insert(&mut self, key: String, val: i32) {
        self.dic.insert(key, val);
    }

    fn sum(&self, prefix: String) -> i32 {
        let mut sm = 0;
        for (k, &v) in &self.dic {
            if k.starts_with(&prefix) {
                sm += v;
            }
        }
        sm
    }
}
