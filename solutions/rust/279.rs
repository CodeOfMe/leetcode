// 279. Perfect Squares
use std::collections::HashSet;

impl Solution {
    pub fn num_squares(n: i32) -> i32 {
        // 忠实还原 Python 的集合式 BFS：当前边界集合每个和加上所有平方数得到下一层，
        // 去掉已出现的值。用 HashSet 模拟集合，并只保留不超过 n 的和（剪枝）。
        if n <= 0 {
            return 0;
        }
        let mut root_n = (n as f64).sqrt() as i32;
        while (root_n + 1) as i64 * (root_n + 1) as i64 <= n as i64 {
            root_n += 1;
        }
        while root_n as i64 * root_n as i64 > n as i64 {
            root_n -= 1;
        }

        let mut coins: HashSet<i32> = HashSet::new();
        let mut q: HashSet<i32> = HashSet::new();
        for i in 1..=root_n {
            coins.insert(i * i);
            q.insert(i * i);
        }
        let mut seen: HashSet<i32> = q.clone();

        let mut move_count: i32 = 1;
        while !q.is_empty() {
            if q.contains(&n) {
                return move_count;
            }
            let mut nxt: HashSet<i32> = HashSet::new();
            for &sm in &q {
                for &c in &coins {
                    let v = sm + c;
                    if v > n {
                        continue; // 超过 n 永远凑不出，剪枝
                    }
                    if v == n {
                        return move_count + 1;
                    }
                    if !seen.contains(&v) {
                        seen.insert(v);
                        nxt.insert(v);
                    }
                }
            }
            q = nxt;
            move_count += 1;
        }
        move_count // 四平方和定理保证 move <= 4
    }
}
