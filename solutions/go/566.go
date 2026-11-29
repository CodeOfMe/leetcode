// 566. Reshape the Matrix
package sol

// 展平后按 r*c 重组；若元素总数不符则返回原矩阵
func matrixReshape(nums [][]int, r int, c int) [][]int {
	m := len(nums)
	n := len(nums[0])
	// 展平为一维
	flat := make([]int, 0, m*n)
	for _, row := range nums {
		flat = append(flat, row...)
	}
	// 元素总数不符，返回原矩阵
	if r*c != len(flat) {
		return nums
	}
	// 按要求分割重组为 r 行 c 列
	out := make([][]int, r)
	for i := 0; i < r; i++ {
		out[i] = make([]int, c)
		copy(out[i], flat[c*i:c*(i+1)])
	}
	return out
}
