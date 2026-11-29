// 1081. Smallest Subsequence of Distinct Characters
use std::collections::HashMap;

impl Solution {
    // 寻找字符串 S 的最短子序列，使其包含 S 中每个不同字符恰好一次（字典序最小）。
    pub fn smallest_subsequence(s: String) -> String {
        let bytes = s.as_bytes();
        // last[c] 记录每个字符最后出现的位置
        let mut last: HashMap<u8, usize> = HashMap::new();
        for (i, &c) in bytes.iter().enumerate() {
            last.insert(c, i);
        }

        let mut res: Vec<u8> = Vec::new(); // 结果字符串
        let mut left = 0usize; // 左指针

        while !last.is_empty() { // 当 last 不为空时继续循环
            // 找到 last 中最小的索引值
            let right = last.values().copied().min().unwrap();

            // 在左区间 [left, right] 内寻找最左侧且不在结果字符串中的最小字符及其索引
            let mut best_c = 0u8;
            let mut best_i: usize = usize::MAX;
            for i in left..=right {
                if res.contains(&bytes[i]) {
                    continue; // 已在结果中
                }
                if best_i == usize::MAX || bytes[i] < bytes[best_i] {
                    best_c = bytes[i];
                    best_i = i;
                }
            }

            left = best_i + 1; // 更新左指针为当前字符的下一个位置
            res.push(best_c);  // 将找到的字符添加到结果
            last.remove(&best_c); // 从 last 中删除该字符以防止重复使用
        }
        String::from_utf8(res).unwrap()
    }
}
