// 947. Most Stones Removed with Same Row or Column
use std::collections::{HashMap, HashSet};

impl Solution {
    // 移除石子问题：DFS 统计独立岛数量，答案 = 石子数 - 岛数。
    // points 存所有点；rows/cols 是行、列索引。从每个仍在 points 的点起 DFS，
    // 沿同行/同列且仍在 points 的点递归，并移除访问过的点。
    pub fn remove_stones(stones: Vec<Vec<i32>>) -> i32 {
        let mut points: HashSet<(i32, i32)> = HashSet::new();
        let mut rows: HashMap<i32, Vec<i32>> = HashMap::new();
        let mut cols: HashMap<i32, Vec<i32>> = HashMap::new();
        for s in &stones {
            points.insert((s[0], s[1]));
            rows.entry(s[0]).or_default().push(s[1]);
            cols.entry(s[1]).or_default().push(s[0]);
        }
        // 用显式栈做 DFS，避免闭包借用冲突
        let mut island = 0;
        for s in &stones {
            let start = (s[0], s[1]);
            if !points.contains(&start) {
                continue;
            }
            let mut stack = vec![start];
            while let Some((i, j)) = stack.pop() {
                if !points.remove(&(i, j)) {
                    continue; // 已访问
                }
                if let Some(ys) = rows.get(&i) {
                    for &y in ys {
                        if points.contains(&(i, y)) {
                            stack.push((i, y));
                        }
                    }
                }
                if let Some(xs) = cols.get(&j) {
                    for &x in xs {
                        if points.contains(&(x, j)) {
                            stack.push((x, j));
                        }
                    }
                }
            }
            island += 1;
        }
        stones.len() as i32 - island
    }
}
