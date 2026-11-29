// 643. Maximum Average Subarray I
package sol

// findMaxAverage 定长滑动窗口：维护窗口和，求最大均值
func findMaxAverage(nums []int, k int) float64 {
	// 初始化前 k 个元素之和
	windowSum := 0
	for i := 0; i < k; i++ {
		windowSum += nums[i]
	}
	maxAvg := float64(windowSum) / float64(k)
	j := 0
	for i := k; i < len(nums); i++ {
		windowSum += nums[i]
		windowSum -= nums[j]
		currAvg := float64(windowSum) / float64(k)
		if currAvg > maxAvg {
			maxAvg = currAvg
		}
		j++
	}
	return maxAvg
}
