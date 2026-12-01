// 1036. Escape a Large Maze
use std::collections::{HashSet, VecDeque};

impl Solution {
    // 坐标打包成一个 64 位整数做哈希键：i * 1000000 + j（坐标不超过 10^6）。
    fn key2(i: i32, j: i32) -> i64 {
        i as i64 * 1000000 + j as i64
    }

    // check：从 start 出发的 BFS。blocked 至多 nblk 个格子，最多能围住 limit = nblk*(nblk-1)/2 个格子。
    // 碰到 end 返回 true；访问格子数超过 limit 说明起点没被围死，返回 true；BFS 在 limit 内耗尽则被围住，返回 false。
    fn check(blocked: &HashSet<i64>, nblk: usize, start: &Vec<i32>, end: &Vec<i32>) -> bool {
        let (si, sj) = (start[0], start[1]);
        let (ti, tj) = (end[0], end[1]);
        if si == ti && sj == tj {
            return true;
        }

        let limit = (nblk * (nblk.saturating_sub(1))) / 2; // 最多能被围住的格子数

        let mut q: VecDeque<i64> = VecDeque::new();
        q.push_back(Self::key2(si, sj));
        let mut vis: HashSet<i64> = HashSet::new();
        vis.insert(Self::key2(si, sj));

        while let Some(cur) = q.pop_front() {
            let i = (cur / 1000000) as i32;
            let j = (cur % 1000000) as i32;
            for d in 0..4 {
                let (mut x, mut y) = (i, j);
                match d {
                    0 => x += 1,
                    1 => x -= 1,
                    2 => y += 1,
                    _ => y -= 1,
                }
                if x < 0 || x >= 1000000 || y < 0 || y >= 1000000 {
                    continue;
                }
                let k = Self::key2(x, y);
                if vis.contains(&k) || blocked.contains(&k) {
                    continue;
                }
                if x == ti && y == tj {
                    return true; // 到达终点
                }
                vis.insert(k);
                if vis.len() > limit {
                    return true; // 没被围死
                }
                q.push_back(k);
            }
        }
        false // BFS 在 limit 内耗尽，被围住
    }

    pub fn is_escape_possible(blocked: Vec<Vec<i32>>, source: Vec<i32>, target: Vec<i32>) -> bool {
        if blocked.is_empty() {
            return true; // 没有被阻塞的格子，直接可达
        }
        let bset: HashSet<i64> = blocked
            .iter()
            .map(|b| Self::key2(b[0], b[1]))
            .collect();
        let nblk = bset.len(); // 去重后的 blocked 数量

        Self::check(&bset, nblk, &source, &target) && Self::check(&bset, nblk, &target, &source)
    }
}
