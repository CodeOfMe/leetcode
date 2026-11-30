// 771. Jewels and Stones
use std::collections::HashSet;

impl Solution {
    pub fn num_jewels_in_stones(jewels: String, stones: String) -> i32 {
        let sj: HashSet<char> = jewels.chars().collect();
        stones.chars().filter(|s| sj.contains(s)).count() as i32
    }
}
