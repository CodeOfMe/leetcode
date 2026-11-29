// 983. Minimum Cost For Tickets
impl Solution {
    pub fn mincost_tickets(days: Vec<i32>, costs: Vec<i32>) -> i32 {
        let day_set: std::collections::HashSet<i32> = days.iter().cloned().collect();
        let last = *days.last().unwrap() as usize;
        let mut dp = vec![0i32; 366];
        for i in 1..=last {
            if !day_set.contains(&(i as i32)) {
                dp[i] = dp[i - 1]; // 非旅行日继承前一天
            } else {
                let a = dp[i - 1] + costs[0];
                let b = dp[i.saturating_sub(7)] + costs[1];
                let c = dp[i.saturating_sub(30)] + costs[2];
                dp[i] = a.min(b).min(c);
            }
        }
        dp[last]
    }
}
