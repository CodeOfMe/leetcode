// 165. Compare Version Numbers
package sol

import "strconv"

// compareVersion 比较两个版本号，version1 大于返回 1，小于返回 -1，等于返回 0。
func compareVersion(version1 string, version2 string) int {
	a := splitVersion(version1)
	b := splitVersion(version2)
	for i := 0; i < len(a) || i < len(b); i++ {
		x, y := 0, 0
		if i < len(a) {
			x = a[i]
		}
		if i < len(b) {
			y = b[i]
		}
		if x > y {
			return 1
		}
		if x < y {
			return -1
		}
	}
	return 0
}

// splitVersion 按 "." 拆分版本号并转为整数列表。
func splitVersion(s string) []int {
	res := []int{}
	cur := ""
	for i := 0; i <= len(s); i++ {
		if i == len(s) || s[i] == '.' {
			v, _ := strconv.Atoi(cur)
			res = append(res, v)
			cur = ""
		} else {
			cur += string(s[i])
		}
	}
	return res
}
