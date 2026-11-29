// 718. Maximum Length of Repeated Subarray
package sol

import (
	"strconv"
	"strings"
)

// 忠实还原 Python 的字符串匹配思路：A 用分隔符 X 包裹，逐步把 B 拼进 sub，
// 若 sub 是 A 的子串则匹配长度加一，否则去掉最旧的一个元素。
func findLength(A []int, B []int) int {
	sa := "X"
	for _, x := range A {
		sa += strconv.Itoa(x) + "X"
	}

	sub := "X"
	res := 0
	for _, x := range B {
		sub += strconv.Itoa(x) + "X"
		if strings.Contains(sa, sub) {
			res++
		} else {
			// 去掉最旧的一个元素：从 sub[1:] 中第一个 X 处截取
			pos := strings.Index(sub[1:], "X") + 1
			sub = sub[pos:]
		}
	}
	return res
}
