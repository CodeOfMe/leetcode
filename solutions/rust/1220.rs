// 1220. Count Vowels Permutation
impl Solution {
    pub fn count_vowel_permutation(n: i32) -> i32 {
        let mod: i64 = 1_000_000_007;
        // dp[i] 表示以第 i 个元音结尾的字符串数量（0:a 1:e 2:i 3:o 4:u）
        let mut dp = [1i64; 5];

        for _ in 0..(n - 1) {
            let mut add = [0i64; 5];
            add[1] = (add[1] + dp[0]) % mod; // 'e' <- 'a'
            add[0] = (add[0] + dp[1]) % mod; // 'a' <- 'e'
            add[2] = (add[2] + dp[1]) % mod; // 'i' <- 'e'
            add[0] = (add[0] + dp[2]) % mod; // 'a' <- 'i'
            add[1] = (add[1] + dp[2]) % mod; // 'e' <- 'i'
            add[3] = (add[3] + dp[2]) % mod; // 'o' <- 'i'
            add[4] = (add[4] + dp[2]) % mod; // 'u' <- 'i'
            add[2] = (add[2] + dp[3]) % mod; // 'i' <- 'o'
            add[4] = (add[4] + dp[3]) % mod; // 'u' <- 'o'
            add[0] = (add[0] + dp[4]) % mod; // 'a' <- 'u'
            dp = add;
        }

        let mut sum = 0;
        for i in 0..5 { sum += dp[i]; }
        (sum % mod) as i32
    }
}
