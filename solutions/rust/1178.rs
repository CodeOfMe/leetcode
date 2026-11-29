// 1178. Number of Valid Words for Each Puzzle
use std::collections::HashMap;

impl Solution {
    // 单词字母集合压成 bitmask 去重计数；每个谜题固定首字母 must，
    // 枚举剩余字母的所有子集 sub，累加 cnt[sub|must]，与 Python 枚举 combinations 等价。
    fn getmask(w: &str) -> i32 {
        let mut m = 0i32;
        for b in w.bytes() {
            m |= 1 << (b - b'a');
        }
        m
    }
    pub fn find_num_of_valid_words(words: Vec<String>, puzzles: Vec<String>) -> Vec<i32> {
        let mut cnt: HashMap<i32, i32> = HashMap::new();
        for w in &words {
            *cnt.entry(Self::getmask(w)).or_insert(0) += 1;
        }
        puzzles.iter().map(|p| {
            let must = 1 << (p.as_bytes()[0] - b'a');
            let mask = Self::getmask(p) ^ must; // rest
            let mut total = 0;
            let mut sub = mask;
            loop {
                total += cnt.get(&(sub | must)).copied().unwrap_or(0);
                if sub == 0 {
                    break;
                }
                sub = (sub - 1) & mask;
            }
            total
        }).collect()
    }
}
