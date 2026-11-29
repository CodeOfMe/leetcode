// 926. Flip String to Monotone Increasing
package sol

import "strings"

// res/cur 初始为 s 中 '0' 的个数（全翻成 1 的成本），逐字符更新最小翻转数
func minFlipsMonoIncr(s string) int {
	res := strings.Count(s, "0")
	cur := res
	for i := 0; i < len(s); i++ {
		var nres, ncur int
		if s[i] == '1' {
			nres = res      // (res, cur+1)
			ncur = cur + 1
		} else {
			nres = res      // (min(res,cur-1), cur-1)
			if cur-1 < nres {
				nres = cur - 1
			}
			ncur = cur - 1
		}
		res, cur = nres, ncur
	}
	return res
}
