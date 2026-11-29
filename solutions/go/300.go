// 300. Longest Increasing Subsequence
package sol

import "sort"

func lengthOfLIS(nums []int) int {
	// 贪心 + 二分：tails 存各长度递增子序列的最小结尾，size 为当前最长长度
	tails := make([]int, len(nums))
	size := 0
	for _, x := range nums {
		// 在 tails[:size] 中二分找第一个 >= x 的位置
		i := sort.Search(size, func(m int) bool { return tails[m] >= x })
		tails[i] = x
		if i+1 > size {
			size = i + 1
		}
	}
	return size
}
