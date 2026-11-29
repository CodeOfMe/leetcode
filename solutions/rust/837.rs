// 837. New 21 Game
impl Solution {
    pub fn new21_game(n: i32, k: i32, w: i32) -> f64 {
        // K 为 0 或 N >= K+W 时必赢
        if k == 0 || n >= k + w {
            return 1.0;
        }
        let mut dp = vec![0.0f64; (n + 1) as usize];
        dp[0] = 1.0;
        let mut wsum = 1.0f64;
        let mut res = 0.0f64;
        for i in 1..=n {
            dp[i as usize] += wsum / w as f64; // 窗口内概率和 / W
            if i < k {
                wsum += dp[i as usize]; // 还能继续抽牌
            } else {
                res += dp[i as usize]; // 已在 [K,N]，计入胜利概率
            }
            if i - w >= 0 {
                wsum -= dp[(i - w) as usize]; // 维护滑动窗口
            }
        }
        res
    }
}
