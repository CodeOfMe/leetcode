// 128. Longest Consecutive Sequence
use std::collections::HashSet;

impl Solution {
    // 用 HashSet 去重，仅从每段起点向后延伸，O(n)
    pub fn longest_consecutive(nums: Vec<i32>) -> i32 {
        let items: HashSet<i32> = nums.into_iter().collect();
        let mut res = 0;
        for &num in &items {
            // num-1 不在集合中，说明 num 是某段连续序列的起点
            if !items.contains(&(num - 1)) {
                let mut n = num;
                let mut cur = 1;
                while items.contains(&(n + 1)) {
                    n += 1;
                    cur += 1;
                }
                if cur > res {
                    res = cur;
                }
            }
        }
        res
    }
}
