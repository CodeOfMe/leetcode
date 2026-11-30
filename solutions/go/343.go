// 343. Integer Break
package sol

// 整数分割：把 n 拆成至少两个正整数之和，求最大乘积
func integerBreak343(n int) int {
    // pre 存储 n 小于 7 时的预计算结果
    pre := []int{0, 1, 1, 2, 4, 6, 9}
    if n < 7 {
        return pre[n] // n < 7 直接返回预计算结果
    }
    // n >= 7 时动态规划递推
    for i := 7; i <= n; i++ {
        a := pre[i-2] * 2
        b := pre[i-3] * 3
        if a > b {
            pre = append(pre, a)
        } else {
            pre = append(pre, b)
        }
    }
    return pre[len(pre)-1]
}
