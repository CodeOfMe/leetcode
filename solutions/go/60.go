// 60. Permutation Sequence
package sol

func getPermutation(n int, k int) string {
	// 阶乘数系统：直接构造第 k 个排列
	fact := make([]int, n+1)
	fact[0] = 1
	for i := 1; i <= n; i++ {
		fact[i] = fact[i-1] * i
	}
	nums := make([]int, n)
	for i := 0; i < n; i++ {
		nums[i] = i + 1
	}
	k--
	var sb []byte
	for pos := 0; pos < n; pos++ {
		idx := k / fact[n-1-pos]
		k %= fact[n-1-pos]
		sb = append(sb, '0'+byte(nums[idx]))
		nums = append(nums[:idx], nums[idx+1:]...)
	}
	return string(sb)
}
