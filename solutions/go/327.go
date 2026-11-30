// 327. 区间和的个数
package sol

import "sort"

// countRangeSum 统计区间和落在 [lower, upper] 内的子数组个数
func countRangeSum(nums []int, lower int, upper int) int {
	// 维护一个有序的前缀和数组 sums，初始含 0
	sums := []int64{0}
	var sm int64 = 0
	var res int64 = 0

	for _, num := range nums {
		sm += int64(num)
		// 用二分查找统计落在区间内的前缀和个数
		r := int64(sort.Search(len(sums), func(i int) bool { return sums[i] >= sm-int64(lower)+1 }))
		l := int64(sort.Search(len(sums), func(i int) bool { return sums[i] >= sm-int64(upper) }))
		res += r - l

		// 把新的前缀和插入有序数组，保持有序（等价 bisect.insort）
		pos := sort.Search(len(sums), func(i int) bool { return sums[i] >= sm })
		sums = append(sums, 0)
		copy(sums[pos+1:], sums[pos:])
		sums[pos] = sm
	}
	return int(res)
}
