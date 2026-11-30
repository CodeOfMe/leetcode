// 275. H-Index II
package sol

// 已排序数组，二分查找最大 h 指数
func hIndex(citations []int) int {
	l, r, res := 0, len(citations)-1, 0
	for l <= r {
		mid := (l + r) / 2
		// 检查 mid 位置是否满足 h 指数条件
		if len(citations)-mid <= citations[mid] {
			res = len(citations) - mid
			r = mid - 1
		} else {
			l = mid + 1
		}
	}
	return res
}
