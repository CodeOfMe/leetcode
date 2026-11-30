// 292. Nim Game
package sol

// 只要 n 不是 4 的倍数先手就能赢
func canWinNim(n int) bool {
    return n%4 != 0
}
