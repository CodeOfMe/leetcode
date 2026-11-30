// 1000. 合并 K 堆石子的最小成本 (Minimum Cost to Merge Stones)
impl Solution {
    // 区间 [i, j] 合并的最小代价
    fn dp(i: usize, j: usize, k: usize, prefix: &[i32], memo: &mut Vec<Vec<i32>>) -> i32 {
        if j - i + 1 < k {
            return 0; // 区间长度小于 K，无需合并
        }
        if memo[i][j] != -1 {
            return memo[i][j];
        }
        let mut res = i32::MAX;
        // 枚举分割点，步长 K-1
        let mut mid = i;
        while mid < j {
            let v = Self::dp(i, mid, k, prefix, memo) + Self::dp(mid + 1, j, k, prefix, memo);
            if v < res { res = v; }
            mid += k - 1;
        }
        // 若区间可完全合并成一堆，则加上区间总和
        if (j - i) % (k - 1) == 0 {
            res += prefix[j + 1] - prefix[i];
        }
        memo[i][j] = res;
        res
    }

    // 每次合并连续 K 堆，返回合并为一堆的最小代价，无法则 -1
    pub fn merge_stones(stones: Vec<i32>, k: i32) -> i32 {
        let k = k as usize;
        let n = stones.len();
        if (n - 1) % (k - 1) != 0 {
            return -1; // 无法合并为一堆
        }
        let mut prefix = vec![0i32; n + 1];
        for i in 0..n {
            prefix[i + 1] = prefix[i] + stones[i];
        }
        let mut memo = vec![vec![-1i32; n]; n];
        Self::dp(0, n - 1, k, &prefix, &mut memo)
    }
}
