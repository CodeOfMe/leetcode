// 309. Best Time to Buy and Sell Stock III
impl Solution {
    pub fn max_profit(prices: Vec<i32>) -> i32 {
        // dp1: max profit while holding a stock; dp2: max profit after the first sell;
        // dp3: max cumulative loss after the second buy (negative). NEG stands for -inf.
        const NEG: i32 = -1_000_000_000;
        let (mut dp1, mut dp2, mut dp3) = (0, 0, NEG);
        for p in prices {
            let ndp1 = dp3 + p;
            let ndp2 = dp1.max(dp2);
            let ndp3 = (dp2 - p).max(dp3);
            dp1 = ndp1; dp2 = ndp2; dp3 = ndp3;
        }
        dp1.max(dp2)   // return the max profit
    }
}
