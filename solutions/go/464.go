// 464. Can I Win
package sol

// 记忆化 minimax DFS。Python 用剩余数字列表的字符串作 memo 键；
// 剩余数字始终是 1..max 的升序子集，用 bitmask 表示同一状态，等价且更省。
func canIWin(maxChoosableInteger int, desiredTotal int) bool {
    // 所有可选数字之和小于目标分数，谁都赢不了
    if (1+maxChoosableInteger)*maxChoosableInteger/2 < desiredTotal {
        return false
    }
    maxc := maxChoosableInteger
    memo := make([]int8, 1<<maxc)
    for i := range memo {
        memo[i] = -1
    }

    var dfs func(mask, total int) bool
    dfs = func(mask, total int) bool {
        if memo[mask] != -1 {
            return memo[mask] == 1
        }
        // 若剩余最大数字 >= 剩余目标，当前玩家直接获胜
        hi := 0
        for i := 0; i < maxc; i++ {
            if mask&(1<<i) != 0 {
                hi = i + 1
            }
        }
        if hi >= total {
            memo[mask] = 1
            return true
        }
        for i := 0; i < maxc; i++ {
            if mask&(1<<i) != 0 {
                // 尝试移除一个数字，看对手是否必输
                if !dfs(mask^(1<<i), total-(i+1)) {
                    memo[mask] = 1
                    return true
                }
            }
        }
        memo[mask] = 0
        return false
    }

    return dfs((1<<maxc)-1, desiredTotal)
}
