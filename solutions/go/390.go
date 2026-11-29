// 390. Elimination Game
package sol

// 数学模拟：head 为剩余序列首项，left 表示本轮从左删，step 为公差
func lastRemaining(n int) int {
    head, left, step, remaining := 1, 1, 1, n
    for remaining > 1 {
        if left == 1 || remaining%2 == 1 {
            head += step // 前进 step 步
        }
        left = 1 - left // 翻转方向
        step *= 2       // 步长翻倍
        remaining /= 2  // 剩余减半
    }
    return head
}
