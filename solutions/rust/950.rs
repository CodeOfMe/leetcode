// 950. Reveal Cards In Increasing Order
use std::collections::VecDeque;

impl Solution {
    pub fn deck_revealed_increasing(deck: Vec<i32>) -> Vec<i32> {
        let mut sorted = deck.clone();
        sorted.sort_unstable();                 // 升序的牌
        let n = sorted.len();
        let mut q: VecDeque<usize> = (0..n).collect(); // 指示器队列
        let mut ans = vec![0i32; n];
        for i in 0..n {
            let pos = q.pop_front().unwrap();   // 最小的牌放到队首位置
            ans[pos] = sorted[i];
            if !q.is_empty() {                  // 队首移到队尾
            let x = q.pop_front().unwrap();
                q.push_back(x);
            }
        }
        ans
    }
}
