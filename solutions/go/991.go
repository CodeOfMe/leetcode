// 991. Broken Calculator
package sol

func brokenCalc(X int, Y int) int {
    // 从 Y 反向推到 X：偶数就 /2，奇数就 +1
    res := 0
    for X < Y {
        if Y%2 == 0 {
            Y /= 2
        } else {
            Y += 1
        }
        res += 1
    }
    // 剩余差值只能用 -1 补
    return res + X - Y
}
