// 136. Single Number
use std::collections::HashSet;

impl Solution {
    // 用 HashSet 做 toggle：没有则加入，再次出现则删除，最后剩下的就是只出现一次的数
    pub fn single_number(nums: Vec<i32>) -> i32 {
        let mut set: HashSet<i32> = HashSet::new();
        for num in nums {
            if set.contains(&num) {
                set.remove(&num);
            } else {
                set.insert(num);
            }
        }
        *set.iter().next().unwrap()
    }
}
