// 336. Palindrome Pairs
use std::collections::HashMap;

impl Solution {
    pub fn palindrome_pairs(words: Vec<String>) -> Vec<Vec<i32>> {
        // 建立单词 -> 下标映射（后出现者覆盖，等价 Python 字典推导）
        let mut index: HashMap<String, i32> = HashMap::new();
        for (i, w) in words.iter().enumerate() {
            index.insert(w.clone(), i as i32);
        }

        let mut res: Vec<Vec<i32>> = Vec::new();
        for (i, w) in words.iter().enumerate() {
            let wb = w.as_bytes();
            let n = wb.len();
            for j in 0..=n {
                let pre = &w[..j];
                let suf = &w[j..];
                let rpre: String = pre.chars().rev().collect();
                let rsuf: String = suf.chars().rev().collect();

                // 前半是回文：反转后半查表
                if rpre == pre {
                    if rsuf != *w {
                        if let Some(&k) = index.get(&rsuf) {
                            res.push(vec![k, i as i32]);
                        }
                    }
                }
                // 后半是回文且不是整个串：反转前半查表
                if j != n && rsuf == suf {
                    if rpre != *w {
                        if let Some(&k) = index.get(&rpre) {
                            res.push(vec![i as i32, k]);
                        }
                    }
                }
                let _ = wb;
            }
        }
        res
    }
}
