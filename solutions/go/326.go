// 326. 3 的幂
package sol

// isPowerOfThree 判断一个数是否是 3 的幂次方
func isPowerOfThree(n int) bool {
	i := int64(1)
	// 循环计算 3 的幂次，直到 i >= n（用 int64 防止溢出）
	for i < int64(n) {
		i *= 3
	}
	// 检查最终结果是否等于 n
	return i == int64(n)
}
