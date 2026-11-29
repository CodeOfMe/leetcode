// 123. Best Time to Buy and Sell Stock III
impl Solution {
    // 至多两笔交易的最大利润。s1/s2 为第一/二笔最高利润，b1/b2 为最低买入成本。
    pub fn max_profit(prices: Vec<i32>) -> i32 {
        let (mut s1, mut s2) = (0, 0);
        let (mut b1, mut b2) = (i32::MIN, i32::MIN); // 负无穷买入成本
        for p in prices {
            if -p > b1 {
                b1 = -p;            // 第一次买入成本
            }
            if b1 + p > s1 {
                s1 = b1 + p;        // 第一笔利润
            }
            if s1 - p > b2 {
                b2 = s1 - p;        // 第二次买入成本
            }
            if b2 + p > s2 {
                s2 = b2 + p;        // 第二笔利润
            }
        }
        s2
    }
}
