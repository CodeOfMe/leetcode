// 1004. Max Consecutive Ones III
package sol

func longestOnes(A []int, K int) int {
	// 初始化零的位置列表，包括边界值 -1 和 len(A)
	zeros := []int{-1}
	for i, c := range A {
		if c == 0 {
			zeros = append(zeros, i)
		}
	}
	zeros = append(zeros, len(A))

	res := 0
	// 遍历零的位置列表，找到最大连续 1 的长度
	for j := K + 1; j < len(zeros); j++ {
		v := zeros[j] - zeros[j-K-1] - 1
		if v > res {
			res = v
		}
	}

	// 对应 Python 的 `res or K and len(A)`：res 非零取 res，否则 K 为 0 取 0，否则取 len(A)
	if res == 0 && K != 0 {
		res = len(A)
	}
	return res
}
