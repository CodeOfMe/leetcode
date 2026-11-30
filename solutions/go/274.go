// 274. H-Index
package sol

import "sort"

func hIndex(citations []int) int {
	// 升序排序后，从左往右找第一个满足 len-i <= citations[i] 的位置
	sort.Ints(citations)
	n := len(citations)
	for i := 0; i < n; i++ {
		if n-i <= citations[i] {
			return n - i
		}
	}
	return 0
}
