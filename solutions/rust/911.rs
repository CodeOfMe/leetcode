// 911. Online Election
use std::collections::HashMap;

// 预先算出每个投票时刻的胜者，查询时用二分定位时刻
pub struct TopVotedCandidate {
    winners: Vec<i32>,
    times: Vec<i32>,
}

impl TopVotedCandidate {
    fn new(persons: Vec<i32>, times: Vec<i32>) -> Self {
        let mut votes: HashMap<i32, i32> = HashMap::new();
        let mut winner = 0;
        let mut winners: Vec<i32> = Vec::with_capacity(times.len());
        for &p in &persons {
            let c = votes.entry(p).or_insert(0);
            *c += 1;
            if *c >= *votes.entry(winner).or_insert(0) {
                winner = p;
            }
            winners.push(winner);
        }
        TopVotedCandidate { winners, times }
    }

    fn q(&self, t: i32) -> i32 {
        // 等价于 bisect.bisect(times, t) - 1
        let mut lo = 0usize;
        let mut hi = self.times.len();
        while lo < hi {
            let mid = lo + (hi - lo) / 2;
            if self.times[mid] <= t { lo = mid + 1; } else { hi = mid; }
        }
        self.winners[lo - 1]
    }
}
