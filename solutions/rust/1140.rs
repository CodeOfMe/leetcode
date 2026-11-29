// 1140. Stone Game II
impl Solution {
    // dp(i,m)：当前玩家从 i 起、最多可拿 2m 堆时能拿到的最大分数
    fn dp(a: &Vec<i32>, memo: &mut Vec<Vec<i32>>, i: usize, m: usize) -> i32 {
        let n = a.len();
        if i + 2 * m >= n {
            return a[i]; // 可全拿
        }
        if memo[i][m] != -1 {
            return memo[i][m];
        }
        let mut best = i32::MAX; // 对手的最小得分
        for x in 1..=2 * m {
            best = best.min(Self::dp(a, memo, i + x, m.max(x)));
        }
        memo[i][m] = a[i] - best;
        memo[i][m]
    }

    pub fn stone_game_ii(stones: Vec<i32>) -> i32 {
        let n = stones.len();
        let mut a = stones;
        // 从后向前累加，a[i] 表示从 i 开始剩余石子总数
        for i in (0..n - 1).rev() {
            a[i] += a[i + 1];
        }
        let mut memo = vec![vec![-1i32; n]; n];
        Self::dp(&a, &mut memo, 0, 1)
    }
}
