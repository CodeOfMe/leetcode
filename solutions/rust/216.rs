// 216. Combination Sum III
use std::collections::VecDeque;

impl Solution {
    // Python 用队列 pop(0)（FIFO 广度优先）：状态 (sm, path, index, k)
    pub fn combination_sum3(k: i32, n: i32) -> Vec<Vec<i32>> {
        let mut res: Vec<Vec<i32>> = Vec::new();
        // (sm, k, index, path)
        let mut queue: VecDeque<(i32, i32, usize, Vec<i32>)> = VecDeque::new();
        queue.push_back((0, k, 0, Vec::new()));
        while let Some((sm, kv, index, path)) = queue.pop_front() {
            for i in index..9 {
                let v = (i + 1) as i32; // nums[i]
                if sm + v < n && kv > 0 {
                    let mut np = path.clone();
                    np.push(v);
                    queue.push_back((sm + v, kv - 1, i + 1, np));
                } else if sm + v == n && kv == 1 {
                    let mut cp = path.clone();
                    cp.push(v);
                    res.push(cp);
                }
            }
        }
        res
    }
}
