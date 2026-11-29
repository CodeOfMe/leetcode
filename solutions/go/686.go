// 686. Repeated String Match
package sol

import "strings"

func repeatedStringMatch(a string, b string) int {
	la, lb := len(a), len(b)
	// 从 1 到 lb/la+2，检查 b 是否是 a 重复 i 次的子串
	maxCnt := 2 + lb/la
	for i := 1; i <= maxCnt; i++ {
		cur := strings.Repeat(a, i)
		if strings.Contains(cur, b) {
			return i
		}
	}
	return -1
}
