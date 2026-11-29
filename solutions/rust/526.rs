// 526. Beautiful Arrangement
impl Solution {
    // 忠实移植 Python 的带记忆化搜索。剩余数字集合等价于位掩码 mask，且 N = popcount(mask)，
    // 用 dp[mask] 记忆等价状态。
    fn solve(mask: usize, n: usize, dp: &mut Vec<i32>, filled: &mut Vec<bool>) -> i32 {
        let mut n_cnt = 0;
        for b in 0..n {
            if mask & (1 << b) != 0 {
                n_cnt += 1;
            }
        }
        if n_cnt == 1 {
            return 1;
        }
        if filled[mask] {
            return dp[mask];
        }
        filled[mask] = true;
        let mut ans = 0;
        for j in 0..n {
            let num = j + 1;
            if mask & (1 << j) == 0 {
                continue;
            }
            // 与原 Python 同条件：num 能放在第 n_cnt 个位置
            if num % n_cnt == 0 || n_cnt % num == 0 {
                ans += Self::solve(mask ^ (1 << j), n, dp, filled);
            }
        }
        dp[mask] = ans;
        ans
    }

    pub fn count_arrangement(n: i32) -> i32 {
        let n = n as usize;
        let size = 1usize << n;
        let mut dp = vec![0i32; size];
        let mut filled = vec![false; size];
        Self::solve(size - 1, n, &mut dp, &mut filled)
    }
}
