// 664. Strange Printer
impl Solution {
    // 区间 DP 带记忆化，求打印 s[i..j] 的最少操作次数
    fn dp(s: &[u8], memo: &mut Vec<Vec<i32>>, i: usize, j: usize) -> i32 {
        if i > j {
            return 0;
        }
        if memo[i][j] != -1 {
            return memo[i][j];
        }
        let mut ans = Self::dp(s, memo, i + 1, j) + 1;
        let mut k = i + 1;
        while k <= j {
            if s[k] == s[i] {
                let cand = Self::dp(s, memo, i, k - 1) + Self::dp(s, memo, k + 1, j);
                if cand < ans {
                    ans = cand;
                }
            }
            k += 1;
        }
        memo[i][j] = ans;
        ans
    }

    pub fn strange_printer(s: String) -> i32 {
        let bytes = s.as_bytes();
        let n = bytes.len();
        if n == 0 {
            return 0;
        }
        let mut memo = vec![vec![-1i32; n]; n];
        Self::dp(bytes, &mut memo, 0, n - 1)
    }
}
