// 933. Number of Recent Calls
use std::collections::VecDeque;

// RecentCounter 用队列保存最近 3000ms 内的时间戳。
pub struct RecentCounter {
    q: VecDeque<i32>,
}

impl RecentCounter {
    fn new() -> Self {
        RecentCounter { q: VecDeque::new() }
    }

    fn ping(&mut self, t: i32) -> i32 {
        self.q.push_back(t);
        while let Some(&front) = self.q.front() {
            if front < t - 3000 { self.q.pop_front(); } else { break; }
        }
        self.q.len() as i32
    }
}
