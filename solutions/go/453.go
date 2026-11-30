// 453. Minimum Moves to Equal Array Elements
package sol

// 总和减去最小值的 n 倍即为解（用 int64 防溢出）
func minMoves(nums []int) int {
	var sum int64
	mn := nums[0]
	for _, x := range nums {
		sum += int64(x)
		if x < mn {
			mn = x
		}
	}
	return int(sum-int64(mn)*int64(len(nums)))
}
