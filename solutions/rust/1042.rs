// 1042. Flower Planting With No Adjacent
use std::collections::HashSet;

impl Solution {
    // 邻接表 + 贪心，每个花园取 1..4 中最小未被相邻占用的颜色
    pub fn garden_no_adj(n: i32, paths: Vec<Vec<i32>>) -> Vec<i32> {
        let n = n as usize;
        let mut res = vec![0; n];
        let mut g: Vec<Vec<usize>> = vec![Vec::new(); n];
        for p in &paths {
            let x = (p[0] - 1) as usize;
            let y = (p[1] - 1) as usize;
            g[x].push(y);
            g[y].push(x);
        }
        for i in 0..n {
            let used: HashSet<i32> = g[i].iter().map(|&j| res[j]).collect();
            for c in 1..=4 {
                if !used.contains(&c) {
                    res[i] = c;
                    break;
                }
            }
        }
        res
    }
}
