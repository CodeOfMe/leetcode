// 441. Arranging Coins
package sol

// 贪心：逐层累加硬币数，累加和超过 n 时停止，返回可放置的层数。
func arrangeCoins(n int) int {
    var sm int64 = 0 // 当前累加和
    res := 0         // 最多层数
    for i := 1; i <= n; i++ {
        sm += int64(i) // 累加当前层的硬币数
        if sm > int64(n) {
            break // 超过 n 则停止
        }
        res++ // 层数加一
    }
    return res
}
