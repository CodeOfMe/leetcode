// 808. Soup Servings
use std::collections::HashMap;

impl Solution {
    pub fn soup_servings(n: i32) -> f64 {
        // 带记忆化的递归概率。当 n 很大时概率趋于 1，直接返回 1，否则把结果四舍五入到 5 位小数。
        if n > 4800 {
            return 1.0;
        }
        let mut visited: HashMap<(i32, i32), f64> = HashMap::new();
        let ans = dfs(n, n, &mut visited);
        // 四舍五入到 5 位小数
        (ans * 1e5).round() / 1e5
    }
}

/// 求 A 汤先(或同时)喝完的概率：a<b 为 1，a==b 为 0.5，b<a 为 0。
fn dfs(a: i32, b: i32, visited: &mut HashMap<(i32, i32), f64>) -> f64 {
    if let Some(&v) = visited.get(&(a, b)) {
        return v;
    }
    if a <= 0 || b <= 0 {
        if a < b {
            return 1.0;
        } else if a == b {
            return 0.5;
        } else {
            return 0.0;
        }
    }
    let v = 0.25
        * (dfs(a - 100, b, visited)
            + dfs(a - 75, b - 25, visited)
            + dfs(a - 50, b - 50, visited)
            + dfs(a - 25, b - 75, visited));
    visited.insert((a, b), v);
    v
}
