// 188. Best Time to Buy and Sell Stock IV
impl Solution {
    // 若 k 不小于天数一半，正收益直接累加；否则 DP
    pub fn max_profit(k: i32, prices: Vec<i32>) -> i32 {
        let k = k as usize;
        if k >= prices.len() / 2 {
            let mut s = 0;
            for i in 1..prices.len() {
                let d = prices[i] - prices[i - 1];
                if d > 0 { s += d; }
            }
            return s;
        }
        let neg = i32::MIN / 2;
        let mut dp0 = vec![0i32; k + 1];
        let mut dp1 = vec![neg; k + 1];
        for &price in &prices {
            for i in 0..=k {
                if i > 0 && dp1[i - 1] + price > dp0[i] { dp0[i] = dp1[i - 1] + price; }
                if dp0[i] - price > dp1[i] { dp1[i] = dp0[i] - price; }
            }
        }
        dp0[k]
    }
}
