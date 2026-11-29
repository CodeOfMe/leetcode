// 414. Third Maximum Number
package sol

import "sort"

// Python 版用 list(set(nums)) 去重，但集合遍历顺序不可复现；注释里把 s 描述为
// 有序（末元素最大、倒数第三为第三大），故这里忠实实现为「去重 + 升序排序」。
func thirdMax(nums []int) int {
	s := append([]int{}, nums...)
	sort.Ints(s)
	uniq := s[:0]
	for i, v := range s {
		if i == 0 || v != s[i-1] {
			uniq = append(uniq, v)
		}
	}
	// 升序时末元素最大，Python 里的过滤分支不会触发，保留语义
	if len(uniq) >= 3 {
		return uniq[len(uniq)-3]
	}
	return uniq[len(uniq)-1]
}
