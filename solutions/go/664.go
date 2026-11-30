// 664. Strange Printer
package sol

func strangePrinter(s string) int {
    n := len(s)
    memo := make([][]int, n)
    for i := range memo {
        memo[i] = make([]int, n)
        for j := range memo[i] {
            memo[i][j] = -1
        }
    }
    // 区间 DP 带记忆化，求打印 s[i..j] 的最少操作次数
    var dp func(i, j int) int
    dp = func(i, j int) int {
        if i > j {
            return 0
        }
        if memo[i][j] != -1 {
            return memo[i][j]
        }
        ans := dp(i+1, j) + 1
        for k := i + 1; k <= j; k++ {
            if s[k] == s[i] {
                if v := dp(i, k-1) + dp(k+1, j); v < ans {
                    ans = v
                }
            }
        }
        memo[i][j] = ans
        return ans
    }
    if n == 0 {
        return 0
    }
    return dp(0, n-1)
}
