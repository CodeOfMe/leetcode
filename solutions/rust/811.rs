// 811. Subdomain Visit Count
use std::collections::HashMap;

impl Solution {
    // 统计每个域名及其所有父域的访问量，返回 "count domain" 字符串数组。
    pub fn subdomain_visits(cpdomains: Vec<String>) -> Vec<String> {
        let mut counter: HashMap<String, i64> = HashMap::new();
        for cpdomain in &cpdomains {
            // 空格分隔访问量与域名
            let sp = cpdomain.find(' ').unwrap();
            let count: i64 = cpdomain[..sp].parse().unwrap();
            // 域名按点切分成各段
            let domains: Vec<&str> = cpdomain[sp + 1..].split('.').collect();
            // 从第 i 段拼到末尾，作为一个域名累加
            for i in 0..domains.len() {
                let key = domains[i..].join(".");
                *counter.entry(key).or_insert(0) += count;
            }
        }
        let mut res = Vec::new();
        for (k, v) in counter.iter() {
            res.push(format!("{} {}", v, k));
        }
        res
    }
}
