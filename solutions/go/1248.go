// 1248. Count Number of Nice Subarrays
package sol

// 奇数下标列表加哨兵 -1 与 n；对每个恰含 k 个奇数的窗口累加左右可选数之积
func numberOfSubarrays(nums []int, k int) int {
	odds := []int{-1}
	for i, num := range nums {
		if num%2 == 1 {
			odds = append(odds, i)
		}
	}
	odds = append(odds, len(nums))
	ans := 0
	for j := k; j < len(odds)-1; j++ {
		ans += (odds[j-k+1] - odds[j-k]) * (odds[j+1] - odds[j])
	}
	return ans
}
