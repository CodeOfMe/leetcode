// 995. Minimum Number of K Consecutive Bit Flips
use std::collections::VecDeque;

impl Solution {
    pub fn min_k_bit_flips(a: Vec<i32>, k: i32) -> i32 {
        // 用队列 q 记录每个翻转区间的结束位置；队列长度奇偶决定当前位置是否被翻转。
        let mut q: VecDeque<i32> = VecDeque::new();
        let mut res = 0;
        let n = a.len();
        for i in 0..n {
            if q.len() % 2 != 0 && a[i] == 1 || q.len() % 2 == 0 && a[i] == 0 {
                res += 1;
                q.push_back(i as i32 + k - 1);
            }
            if let Some(&f) = q.front() {
                if f as usize == i {
                    q.pop_front();
                }
            }
            if let Some(&b) = q.back() {
                if b as usize >= n {
                    return -1;
                }
            }
        }
        res
    }
}
