// 798. Smallest Rotation with Highest Score
package sol

// pmod 实现 Python 风格的取模：结果始终非负。
func pmod(a, b int) int {
	r := a % b
	if r < 0 {
		r += b
	}
	return r
}

func bestRotation(a []int) int {
	n := len(a)
	change := make([]int, n)
	for i := range change {
		change[i] = 1
	}
	// 统计每次旋转后得分相对上一次的增量
	for i := 0; i < n; i++ {
		change[pmod(i-a[i]+1, n)]--
	}
	for i := 1; i < n; i++ {
		change[i] += change[i-1]
	}
	// 返回最高得分对应的最小旋转下标
	best := 0
	for i := 1; i < n; i++ {
		if change[i] > change[best] {
			best = i
		}
	}
	return best
}
