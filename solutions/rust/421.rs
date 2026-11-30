// 421. 数组中两个数的最大异或值
use std::collections::HashSet;

impl Solution {
    pub fn find_maximum_xor(nums: Vec<i32>) -> i32 {
        let mut ans = 0;
        for bit in (0..=30).rev() {
            // 将当前的 ans 左移一位，相当于在二进制表示中增加一个 0
            ans <<= 1;
            // 尝试将当前位设置为 1，并记录是否可以形成最大异或值
            let attempt = ans | 1;
            // 使用集合存储前缀值
            let mut prefix: HashSet<i32> = HashSet::new();
            for &x in &nums {
                // 计算当前 x 在第 bit 位的前缀值
                let p = x >> bit;
                // 如果存在一个之前出现过的前缀，与尝试值异或后等于 ans，则更新最大结果
                if prefix.contains(&(attempt ^ p)) {
                    ans = attempt;
                    break;
                }
                // 将当前前缀添加到集合中
                prefix.insert(p);
            }
        }
        ans
    }
}
