// 576. Out of Boundary Paths
package sol

const mod576 = 1000000007

// findPaths 记忆化搜索：在 maxMove 步内从 (startRow,startCol) 走出边界的方案数
func findPaths(m int, n int, maxMove int, startRow int, startCol int) int {
    type key struct{ i, j, k int }
    memo := map[key]int{}

    var dfs func(i, j, k int) int
    dfs = func(i, j, k int) int {
        out := i < 0 || j < 0 || i >= m || j >= n
        if k >= 0 && out {
            return 1 // 越界且步数未用尽，记一次成功
        }
        if k < 0 {
            return 0 // 步数用尽仍未越界
        }
        kk := key{i, j, k}
        if v, ok := memo[kk]; ok {
            return v
        }
        res := 0
        res += dfs(i+1, j, k-1)
        res += dfs(i-1, j, k-1)
        res += dfs(i, j+1, k-1)
        res += dfs(i, j-1, k-1)
        res %= mod576
        memo[kk] = res
        return res
    }
    return dfs(startRow, startCol, maxMove)
}
