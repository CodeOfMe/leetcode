// 981. Time Based Key-Value Store
use std::collections::HashMap;

// 每个 key 对应两个平行 Vec：times 存递增时间戳，values 存对应值。
// get 用二分定位最后一个 <= timestamp 的值。
pub struct TimeMap {
    times: HashMap<String, Vec<i32>>,
    values: HashMap<String, Vec<String>>,
}

impl TimeMap {
    fn new() -> Self {
        TimeMap { times: HashMap::new(), values: HashMap::new() }
    }

    fn set(&mut self, key: String, value: String, timestamp: i32) {
        self.times.entry(key.clone()).or_default().push(timestamp);
        self.values.entry(key).or_default().push(value);
    }

    fn get(&self, key: String, timestamp: i32) -> String {
        match self.times.get(&key) {
            None => String::new(),
            Some(ts) => {
                // 找第一个 > timestamp 的下标，前一个即 <= timestamp
                let mut lo = 0usize;
                let mut hi = ts.len();
                while lo < hi {
                    let mid = (lo + hi) / 2;
                    if ts[mid] <= timestamp {
                        lo = mid + 1;
                    } else {
                        hi = mid;
                    }
                }
                if lo > 0 {
                    self.values[&key][lo - 1].clone()
                } else {
                    String::new()
                }
            }
        }
    }
}
