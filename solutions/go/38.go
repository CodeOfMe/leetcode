// 38. Count and Say
package sol

import (
	"strconv"
)

func countAndSay(n int) string {
	// 初始字符串为 "1"，循环 n-1 次生成第 n 个序列
	curr := "1"
	for i := 0; i < n-1; i++ {
		tmp := ""
		cnt := 1
		// 遍历当前字符串的每一个字符，做游程编码
		for j := 0; j < len(curr); j++ {
			if j > 0 && curr[j-1] == curr[j] {
				cnt += 1
			} else if j > 0 {
				tmp += strconv.Itoa(cnt)
				tmp += string(curr[j-1])
				cnt = 1
			}
			if j == len(curr)-1 {
				tmp += strconv.Itoa(cnt)
				tmp += string(curr[j])
			}
		}
		curr = tmp
	}
	return curr
}
