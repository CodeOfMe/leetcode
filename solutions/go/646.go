// 646. Maximum Length of Pair Chain
package sol

import "sort"

// findLongestChain 按每对第二个值排序后贪心：前驱右值 < 当前左值即可延长链路
func findLongestChain(pairs [][]int) int {
	sort.Slice(pairs, func(i, j int) bool { return pairs[i][1] < pairs[j][1] })
	res, pre := 1, pairs[0][1]
	for _, p := range pairs[1:] {
		if pre < p[0] {
			pre = p[1]
			res++
		}
	}
	return res
}
