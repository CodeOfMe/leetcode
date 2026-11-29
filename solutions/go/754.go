// 754. Reach a Number
package sol

// 贪心：每次多走一步 step，pos 累加 step。当 pos >= target 且 (pos-target) 为偶数时收敛。
func reachNumber(target int) int {
    if target < 0 {
        target = -target // 取绝对值
    }
    pos, step := 0, 0
    for pos < target || (pos-target)%2 != 0 {
        step++
        pos += step
    }
    return step
}
