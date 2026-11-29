// 70. Climbing Stairs
use std::collections::HashMap;

impl Solution {
    pub fn climb_stairs(n: i32) -> i32 {
        // 自顶向下记忆化搜索
        let mut memo = HashMap::new();
        Self::dfs(0, n, &mut memo)
    }

    fn dfs(i: i32, n: i32, memo: &mut HashMap<i32, i32>) -> i32 {
        if i >= n {
            return if i == n { 1 } else { 0 };
        }
        if let Some(&v) = memo.get(&i) {
            return v;
        }
        let v = Self::dfs(i + 1, n, memo) + Self::dfs(i + 2, n, memo);
        memo.insert(i, v);
        v
    }
}
