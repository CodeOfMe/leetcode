// 187. Repeated DNA Sequences
use std::collections::HashMap;

impl Solution {
    // 滑动窗口统计每个长度 10 子串的出现次数，返回出现超过一次的
    pub fn find_repeated_dna_sequences(s: String) -> Vec<String> {
        let mut cnt: HashMap<&str, i32> = HashMap::new();
        let mut res = Vec::new();
        let b = s.as_bytes();
        let mut i = 0;
        while i + 10 <= b.len() {
            let sub = &s[i..i + 10];
            let c = cnt.entry(sub).or_insert(0);
            *c += 1;
            if *c == 2 {
                // 恰好第二次时加入，天然去重
                res.push(sub.to_string());
            }
            i += 1;
        }
        res
    }
}
