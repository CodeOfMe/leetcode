// 1049. Last Stone Weight II
impl Solution {
    // 子集和可达集合 DP，dp |= {a+i}；答案 min |sum - 2*i|。
    pub fn last_stone_weight_ii(a: Vec<i32>) -> i32 {
        let sum_a: i32 = a.iter().sum();
        let mut dp = vec![false; (sum_a + 1) as usize];
        dp[0] = true;
        let mut reachable = 0;
        for &v in &a {
            let mut i = reachable;
            loop {
                if dp[i as usize] {
                    dp[(i + v) as usize] = true;
                }
                if i == 0 {
                    break;
                }
                i -= 1;
            }
            reachable += v;
        }
        let mut ans = sum_a;
        for i in 0..=sum_a {
            if dp[i as usize] {
                ans = ans.min((sum_a - 2 * i).abs());
            }
        }
        ans
    }
}
