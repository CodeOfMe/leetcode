// 967. 连续差相同的数字 (Numbers With Same Consecutive Differences)
use std::collections::HashSet;

impl Solution {
    // 返回所有相邻两位差为 K 的长度为 N 的数字
    pub fn nums_same_consec_diff(n: i32, k: i32) -> Vec<i32> {
        // 初始集合包含 0 到 9
        let mut q: HashSet<i32> = (0..10).collect();

        for _ in 0..(n - 1) { // 构造长度为 N 的数
            let mut nw: HashSet<i32> = HashSet::new();
            for &num in &q {
                let last = num % 10;
                if num != 0 && 0 <= last + k && last + k <= 9 {
                    nw.insert(num * 10 + last + k);
                }
                if num != 0 && 0 <= last - k && last - k <= 9 {
                    nw.insert(num * 10 + last - k);
                }
            }
            q = nw;
        }

        q.into_iter().collect()
    }
}
