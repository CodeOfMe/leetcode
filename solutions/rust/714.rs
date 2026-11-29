// 714. Best Time to Buy and Sell Stock with Transaction Fee
impl Solution {
    pub fn max_profit(prices: Vec<i32>, fee: i32) -> i32 {
        // pre0 持有现金，pre1 持有股票；用 f64 的 -inf 代表 Python 的 -inf
        let mut pre0 = 0.0f64;
        let mut pre1 = f64::NEG_INFINITY;
        for x in prices {
            let p = x as f64;
            let p0 = pre1 + p - fee as f64;
            let p1 = pre0 - p;
            if p0 > pre0 {
                pre0 = p0;
            }
            if p1 > pre1 {
                pre1 = p1;
            }
        }
        pre0 as i32
    }
}
