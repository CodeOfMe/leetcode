// 650. 2 Keys Keyboard
package sol

// minSteps 贪心模拟：cur 为当前 'A' 数量，copy 为剪贴板数量，steps 为操作数
func minSteps(n int) int {
	cur, copy, steps := 1, 0, 0
	for cur != n {
		if copy < cur && (n-cur)%cur == 0 {
			copy = cur // 执行复制
		} else {
			cur += copy // 执行粘贴
		}
		steps++
	}
	return steps
}
