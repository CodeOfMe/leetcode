// 464. Can I Win
impl Solution {
    // 记忆化 minimax DFS。Python 用剩余数字列表的字符串作 memo 键；
    // 剩余数字始终是 1..max 的升序子集，用 bitmask 表示同一状态，等价且更省。
    fn dfs(mask: usize, total: i32, maxc: i32, memo: &mut Vec<i8>) -> bool {
        if memo[mask] != -1 {
            return memo[mask] == 1;
        }
        // 若剩余最大数字 >= 剩余目标，当前玩家直接获胜
        let mut hi = 0;
        for i in 0..maxc {
            if mask & (1usize << i) != 0 {
                hi = i + 1;
            }
        }
        if hi >= total {
            memo[mask] = 1;
            return true;
        }
        for i in 0..maxc {
            if mask & (1usize << i) != 0 {
                // 尝试移除一个数字，看对手是否必输
                if !Self::dfs(mask ^ (1usize << i), total - (i + 1), maxc, memo) {
                    memo[mask] = 1;
                    return true;
                }
            }
        }
        memo[mask] = 0;
        false
    }

    pub fn can_i_win(max_choosable_integer: i32, desired_total: i32) -> bool {
        // 所有可选数字之和小于目标分数，谁都赢不了
        if (1 + max_choosable_integer) * max_choosable_integer / 2 < desired_total {
            return false;
        }
        let maxc = max_choosable_integer;
        let mut memo = vec![-1i8; 1usize << maxc];
        Self::dfs((1usize << maxc) - 1, desired_total, maxc, &mut memo)
    }
}
