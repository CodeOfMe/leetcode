// 738. Monotone Increasing Digits
package sol

import (
	"strconv"
	"strings"
)

// monotoneIncreasingDigits:
//
//	解题思路：从左向右遍历数字的每一位，记录第一个不满足严格相等的"转折点"位置 pos；
//	一旦发现某位比前一位小，则将 pos 处的数字减一，pos 右边全部变为 9；
//	若 pos 处数字不大于 1，则直接去掉它并把右边全部变成 9。
func monotoneIncreasingDigits(N int) int {
	n, pos := strconv.Itoa(N), 0
	for i := 0; i < len(n); i++ {
		// 如果当前位比前一位小，则需要调整数字使其单调递增
		if i > 0 && n[i] < n[i-1] {
			count := len(n) - 1 - pos
			nines := strings.Repeat("9", count)
			if int(n[pos]-'0') > 1 {
				dec := strconv.Itoa(int(n[pos]-'0') - 1)
				res := n[:pos] + dec + nines
				v, _ := strconv.Atoi(res)
				return v
			}
			v, _ := strconv.Atoi(nines)
			return v
		} else if i > 0 && n[i] != n[i-1] {
			// 记录第一个不满足单调相等的位置
			pos = i
		}
	}
	return N
}
