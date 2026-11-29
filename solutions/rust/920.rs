// 920. Number of Music Playlists
use std::collections::HashMap;

const MOD_920: i64 = 1_000_000_007;

impl Solution {
    // 自顶向下的记忆化搜索：dp(i,j) 表示还放 i 首歌、已用 j 种歌的方案数
    fn dp(i: i32, j: i32, n: i32, k: i32, memo: &mut HashMap<(i32, i32), i64>) -> i64 {
        if i == 0 {
            return 1; // 与 Python 一致：i 为 0 时返回 1
        }
        if let Some(&v) = memo.get(&(i, j)) {
            return v;
        }
        let mj = (j - k).max(0); // max(j-K, 0)
        let r = (Self::dp(i - 1, j - 1, n, k, memo) * (n - j + 1) as i64
            + Self::dp(i - 1, j, n, k, memo) * mj as i64)
            % MOD_920;
        memo.insert((i, j), r);
        r
    }

    pub fn num_music_playlists(n: i32, l: i32, k: i32) -> i32 {
        let mut memo: HashMap<(i32, i32), i64> = HashMap::new();
        Self::dp(l, n, n, k, &mut memo) as i32
    }
}
