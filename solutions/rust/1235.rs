// 1235. Maximum Profit in Job Scheduling
impl Solution {
    pub fn job_scheduling(start_time: Vec<i32>, end_time: Vec<i32>, profit: Vec<i32>) -> i32 {
        let n = start_time.len();
        let mut jobs: Vec<(i32, i32, i32)> = (0..n)
            .map(|i| (start_time[i], end_time[i], profit[i]))
            .collect();
        // 按结束时间排序
        jobs.sort_by_key(|j| j.1);
        // dp 对应 Python 里 dp=[[0,0]]，保存 (结束时间, 最大收益)
        let mut dp_e: Vec<i32> = vec![0];
        let mut dp_v: Vec<i32> = vec![0];
        for &(s, e, p) in &jobs {
            // bisect(dp, [s+1]) - 1：最后一个 end <= s 的下标
            let (mut lo, mut hi) = (0usize, dp_e.len()); // 第一个 end > s 的位置
            while lo < hi {
                let mid = (lo + hi) / 2;
                if dp_e[mid] <= s { lo = mid + 1; } else { hi = mid; }
            }
            let i = lo - 1;
            if dp_v[i] + p > *dp_v.last().unwrap() {
                dp_e.push(e);
                dp_v.push(dp_v[i] + p);
            }
        }
        *dp_v.last().unwrap()
    }
}
