// 409. Longest Palindrome
use std::collections::HashMap;

impl Solution {
    // 统计字符出现次数，偶数次全部计入，奇数次单独处理
    pub fn longest_palindrome(s: String) -> i32 {
        let mut cnt: HashMap<char, i32> = HashMap::new();
        for c in s.chars() {
            *cnt.entry(c).or_insert(0) += 1;
        }

        let mut even = 0;
        let mut odd_big: Vec<i32> = Vec::new();
        let mut odd_small = 0;
        for &v in cnt.values() {
            if v % 2 == 0 {
                even += v;
            } else if v > 1 {
                odd_big.push(v);
            } else {
                odd_small += 1;
            }
        }

        let mut out = even;
        if odd_big.len() == 1 {
            out += odd_big[0];
        } else {
            let sum: i32 = odd_big.iter().sum();
            out += sum - odd_big.len() as i32 + 1;
            if odd_small == 0 && odd_big.is_empty() {
                out -= 1;
            }
        }
        out
    }
}
