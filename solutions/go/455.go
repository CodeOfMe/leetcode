// 455. Assign Cookies
package sol

import "sort"

// 贪心：升序排序后，最小需求配最小可满足的饼干（等价于 Python 降序后从尾部 pop）
func findContentChildren(g []int, s []int) int {
	sort.Ints(g)
	sort.Ints(s)
	i, j, res := 0, 0, 0
	for i < len(g) && j < len(s) {
		if g[i] <= s[j] {
			res++
			i++
			j++
		} else {
			j++
		}
	}
	return res
}
