// 893. Groups of Special-Equivalent Strings
use std::collections::HashSet;

impl Solution {
    pub fn num_special_equiv_groups(a: Vec<String>) -> i32 {
        // 用每串“偶数位排序 + 奇数位排序”的规范键去重
        let mut seen: HashSet<(Vec<u8>, Vec<u8>)> = HashSet::new();
        for s in &a {
            let b = s.as_bytes();
            let mut even: Vec<u8> = Vec::new();
            let mut odd: Vec<u8> = Vec::new();
            let mut i = 0;
            while i < b.len() { even.push(b[i]); i += 2; } // 偶数位
            let mut i = 1;
            while i < b.len() { odd.push(b[i]); i += 2; }  // 奇数位
            even.sort_unstable();
            odd.sort_unstable();
            seen.insert((even, odd));
        }
        seen.len() as i32
    }
}
