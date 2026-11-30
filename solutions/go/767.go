// 767. Reorganize String
package sol

import "sort"

// 忠实还原 Python 的 Counter.most_common 贪心：每次取剩余频次最高的字符，
// 若与上一个相同或计数为 0，则退到次高；都不可用则返回空串。
// most_common 按频次降序、同频次保持首次出现顺序（稳定）。
func reorganizeString(S string) string {
	cnt := [26]int{}
	order := []int{}
	for _, ch := range S {
		idx := int(ch - 'a')
		if cnt[idx] == 0 {
			order = append(order, idx)
		}
		cnt[idx]++
	}
	distinct := len(order)

	res := []byte{}
	n := len(S)
	for len(res) < n {
		// most_common：按 cnt 降序的稳定排序
		mc := append([]int{}, order...)
		sort.SliceStable(mc, func(a, b int) bool {
			return cnt[mc[a]] > cnt[mc[b]]
		})
		i := 0
		c := mc[0]
		for i+1 < distinct && ((len(res) > 0 && res[len(res)-1] == byte(c+'a')) || cnt[c] == 0) {
			i++
			c = mc[i]
		}
		if cnt[c] == 0 || (len(res) > 0 && res[len(res)-1] == byte(c+'a')) {
			return ""
		}
		res = append(res, byte(c+'a'))
		cnt[c]--
	}
	return string(res)
}
