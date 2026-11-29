// 1036. Escape a Large Maze
use std::collections::HashSet;

impl Solution {
    // 坐标打包成一个 64 位整数做哈希键：i * 1000000 + j（坐标不超过 10^6）。
    fn key2(i: i32, j: i32) -> i64 {
        i as i64 * 1000000 + j as i64
    }

    // check：从 start 出发的分层 BFS，最多扩展 blocked.len() 层。
    // 某一层里碰到 end 就返回 true；层数耗尽或队列空仍未碰到就返回 false。
    // 注意（忠实移植 Python 原题解的结果）：Python 里 while 被 break 时 check 返回
    // None（假值），并没有按 LeetCode 官方解法那样再 return True，所以「没被围住」
    // 的用例（如官方示例 3）会判成 false。这里行为与 python3/1036.py 完全一致。
    fn check(blocked: &HashSet<i64>, start: &Vec<i32>, end: &Vec<i32>) -> bool {
        let (si, sj) = (start[0], start[1]);
        let (ti, tj) = (end[0], end[1]);

        let mut level = 0usize;
        let mut q: std::collections::VecDeque<i64> = std::collections::VecDeque::new();
        q.push_back(Self::key2(si, sj));
        let mut vis: HashSet<i64> = HashSet::new();

        while !q.is_empty() {
            let layer_size = q.len(); // 本层处理的个数
            for _ in 0..layer_size {
                let cur = q.pop_front().unwrap();
                let i = (cur / 1000000) as i32;
                let j = (cur % 1000000) as i32;
                if i == ti && j == tj {
                    return true; // 到达终点
                }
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
                    vis.insert(k);
                    q.push_back(k);
                }
            }
            level += 1;
            if level == blocked.len() {
                break; // 步数达到 blocked 数量，提前终止
            }
        }
        false // 队列空（或层数耗尽）都没到终点
    }

    pub fn is_escape_possible(blocked: Vec<Vec<i32>>, source: Vec<i32>, target: Vec<i32>) -> bool {
        if blocked.is_empty() {
            return true; // 没有被阻塞的格子，直接可达
        }
        let bset: HashSet<i64> = blocked
            .iter()
            .map(|b| Self::key2(b[0], b[1]))
            .collect();

        Self::check(&bset, &source, &target) && Self::check(&bset, &target, &source)
    }
}
