// 403. Frog Jump
package sol

// 记忆化搜索：dfs(unit,last) 表示当前在 unit、上次跳 last 步，能否跳到终点。
// 尝试 last-1、last、last+1 三种步长（须 >0 且落点在石头上）。起点必须是 1。
func canCross(stones []int) bool {
    stoneSet := map[int]bool{}
    for _, s := range stones {
        stoneSet[s] = true
    }
    if !stoneSet[1] {
        return false
    }
    target := stones[len(stones)-1]
    type key struct{ unit, last int }
    memo := map[key]bool{}
    var dfs func(unit, last int) bool
    dfs = func(unit, last int) bool {
        if unit == target {
            return true
        }
        k := key{unit, last}
        if v, ok := memo[k]; ok {
            return v
        }
        res := false
        for _, d := range []int{-1, 0, 1} {
            move := last + d
            if move > 0 && stoneSet[unit+move] {
                if dfs(unit+move, move) {
                    res = true
                    break
                }
            }
        }
        memo[k] = res
        return res
    }
    return dfs(1, 1)
}
