// 818. Race Car
use std::collections::{HashSet, VecDeque};

impl Solution {
    // BFS 分层搜索：状态是 (位置, 速度)，每层 cnt 加一；
    // 每步要么加速 (pos+speed, speed*2)，要么原地反向 (pos, ±1)。
    // 位置超出 [-20000, 20000] 的状态直接丢弃。
    pub fn racecar(target: i32) -> i32 {
        let mut q: VecDeque<(i32, i32)> = VecDeque::new();
        q.push_back((0, 1));
        let mut used: HashSet<(i32, i32)> = HashSet::new();
        used.insert((0, 1));
        let mut cnt = 0i32;
        while !q.is_empty() {
            let sz = q.len();
            for _ in 0..sz {
                let (pos, speed) = q.pop_front().unwrap();
                if pos == target {
                    return cnt;
                }
                if pos > 20000 || -20000 > pos {
                    continue;
                }
                let a = (pos + speed, speed * 2);
                if !used.contains(&a) {
                    used.insert(a);
                    q.push_back(a);
                }
                if speed > 0 {
                    let r = (pos, -1);
                    if !used.contains(&r) {
                        used.insert(r);
                        q.push_back(r);
                    }
                } else if speed < 0 {
                    let r = (pos, 1);
                    if !used.contains(&r) {
                        used.insert(r);
                        q.push_back(r);
                    }
                }
            }
            cnt += 1;
        }
        -1
    }
}
