// 122. Best Time to Buy and Sell Stock II
impl Solution {
    // 状态机：dp0 持有股票最大利润，dp1 未持有股票最大利润
    pub fn max_profit(prices: Vec<i32>) -> i32 {
        let mut dp0 = i32::MIN; // 持有为负无穷
        let mut dp1 = 0;        // 未持有为 0
        for p in prices {
            let x = (dp1 - p).max(dp0); // 更新持有状态
            let y = dp1.max(dp0 + p);   // 更新未持有状态
            dp0 = x;
            dp1 = y;
        }
        dp1 // 最后一天不持有的最大利润
    }
}
