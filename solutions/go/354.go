// 354. Russian Doll Envelopes
package sol

import "sort"

// maxEnvelopes 忠实还原 Python 版：按宽度升序、高度降序排序后，
// 对高度做最长递增子序列（二分 tails）。
func maxEnvelopes(envelopes [][]int) int {
	sort.Slice(envelopes, func(i, j int) bool {
		if envelopes[i][0] != envelopes[j][0] {
			return envelopes[i][0] < envelopes[j][0] // 宽度升序
		}
		return envelopes[i][1] > envelopes[j][1] // 高度降序
	})
	tails := []int{}
	for _, e := range envelopes {
		h := e[1]
		// bisectLeft：tails 中第一个 >= h 的位置
		lo, hi := 0, len(tails)
		for lo < hi {
			m := (lo + hi) / 2
			if tails[m] < h {
				lo = m + 1
			} else {
				hi = m
			}
		}
		if lo == len(tails) {
			tails = append(tails, h) // 更长的递增子序列
		} else {
			tails[lo] = h // 替换对应位置
		}
	}
	return len(tails)
}
