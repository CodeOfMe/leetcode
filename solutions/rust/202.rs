// 202. Happy Number
use std::collections::HashSet;

impl Solution {
    // 计算每个字符（数位）的平方和
    fn digit_square_sum(mut n: i32) -> i32 {
        let mut s = 0;
        while n > 0 {
            let d = n % 10;
            s += d * d;
            n /= 10;
        }
        s
    }

    pub fn is_happy(mut n: i32) -> bool {
        // 使用集合记录已经出现过的数字，避免重复计算
        let mut mem: HashSet<i32> = HashSet::new();
        while n != 1 {
            n = Self::digit_square_sum(n);
            if mem.contains(&n) {
                return false; // 出现过，进入循环
            }
            mem.insert(n);
        }
        true
    }
}
