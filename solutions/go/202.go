// 202. Happy Number
package sol

// digitSquareSum 计算每个字符（数位）的平方和
func digitSquareSum(n int) int {
	s := 0
	for n > 0 {
		d := n % 10
		s += d * d
		n /= 10
	}
	return s
}

func isHappy(n int) bool {
	// 使用集合记录已经出现过的数字，避免重复计算
	mem := map[int]bool{}
	for n != 1 {
		n = digitSquareSum(n)
		if mem[n] {
			return false // 出现过，进入循环
		}
		mem[n] = true
	}
	return true
}
