// 826. Most Profit Assigning Work
impl Solution {
    // 把 (difficulty, profit) 按难度排序，工人能力升序，双指针维护当前可得最大利润。
    pub fn max_profit_assignment(difficulty: Vec<i32>, profit: Vec<i32>, mut worker: Vec<i32>) -> i32 {
        let n = difficulty.len();
        let mut jobs: Vec<(i32, i32)> = difficulty.into_iter().zip(profit).collect();
        jobs.sort_by_key(|&(d, _)| d);
        worker.sort_unstable();

        let mut res = 0i32;
        let mut i = 0usize;
        let mut maxp = 0i32;
        for &ability in &worker {
            while i < n && ability >= jobs[i].0 {
                if jobs[i].1 > maxp {
                    maxp = jobs[i].1;
                }
                i += 1;
            }
            res += maxp;
        }
        res
    }
}
