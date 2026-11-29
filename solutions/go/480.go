// 480. Sliding Window Median
package sol

import "sort"

// 维护有序窗口：先排序初始窗口，每次移除最左元素 a 并插入新元素 b，
// 中位数取 window[k/2] 与 window[k-k/2-1] 的平均（对应 Python 的 window[~(k//2)]）
func medianSlidingWindow(nums []int, k int) []float64 {
	window := make([]int, k)
	copy(window, nums[:k])
	sort.Ints(window)

	medians := []float64{}
	for idx := 0; idx+k-1 < len(nums); idx++ {
		a := nums[idx]
		b := nums[idx+k-1]
		mid1 := k / 2
		mid2 := k - k/2 - 1
		medians = append(medians, (float64(window[mid1])+float64(window[mid2]))/2.0)

		// 移除最左元素 a（remove 删除第一个匹配）
		pos := sort.Search(len(window), func(i int) bool { return window[i] >= a })
		window = append(window[:pos], window[pos+1:]...)

		// 插入 b 并保持有序（bisect.insort）
		p := sort.SearchInts(window, b)
		window = append(window, 0)
		copy(window[p+1:], window[p:])
		window[p] = b
	}
	return medians
}
