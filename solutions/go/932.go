// 932. Beautiful Array
package sol

// 递归构造：前半部分由 N-N//2 的美丽数组映射而来，偶数在前奇数在后
func beautifulArray(N int) []int {
	if N == 1 {
		return []int{1}
	}
	half := beautifulArray(N - N/2)
	res := []int{}
	for _, i := range half { // 偶数序列（不超过 N）
		v := i * 2
		if v <= N {
			res = append(res, v)
		}
	}
	for _, i := range half { // 奇数序列
		res = append(res, i*2-1)
	}
	return res
}
