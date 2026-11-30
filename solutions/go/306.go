// 306. Additive Number
package sol

import "strconv"

// 枚举前两个数 (s1=num[:i], s2=num[i:j])，其余交给 DFS 校验加法序列。
// 跳过前导零(长度>1 且以 '0' 开头)的情况，用 int64 存数值。
func isAdditiveNumber(num string) bool {
	n := len(num)
	sub := func(start, length int) int64 {
		v, _ := strconv.ParseInt(num[start:start+length], 10, 64)
		return v
	}
	var dfs func(pre1, pre2 int64, i int) bool
	dfs = func(pre1, pre2 int64, i int) bool {
		if i == n {
			return true
		}
		sm := pre1 + pre2
		str := strconv.FormatInt(sm, 10)
		l := len(str)
		if n-i < l {
			return false
		}
		nw, _ := strconv.ParseInt(num[i:i+l], 10, 64)
		return nw == sm && dfs(pre2, nw, i+l)
	}
	for i := 1; i <= n-2; i++ {
		if num[0] == '0' && i > 1 {
			break
		}
		p1 := sub(0, i)
		for j := i + 1; j <= n-1; j++ {
			if num[i] == '0' && (j-i) > 1 {
				break
			}
			p2 := sub(i, j-i)
			if dfs(p1, p2, j) {
				return true
			}
		}
	}
	return false
}
