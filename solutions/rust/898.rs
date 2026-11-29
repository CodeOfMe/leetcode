// 898. Bitwise ORs of Subarrays
use std::collections::HashSet;

impl Solution {
    pub fn subarray_bitwise_o_rs(a: Vec<i32>) -> i32 {
        // nums 是所有子数组 OR 的去重集合，pre 是以“上一个元素”结尾的 OR 值集合
        let mut nums: HashSet<i32> = HashSet::new();
        let mut pre: HashSet<i32> = HashSet::new();
        for x in a {
            // cur = {x} | {num | x for num in pre}
            let mut cur: HashSet<i32> = HashSet::new();
            cur.insert(x);
            for &num in &pre {
                cur.insert(num | x);
            }
            // nums |= cur
            for &v in &cur {
                nums.insert(v);
            }
            pre = cur;
        }
        nums.len() as i32
    }
}
