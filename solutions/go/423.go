// 423. 从英文中重建数字
package sol

import "strings"

func originalDigits(s string) string {
	// 统计每个字母的出现次数
	cnt := make([]int, 26)
	for i := 0; i < len(s); i++ {
		cnt[s[i]-'a']++
	}
	C := func(ch byte) int { return cnt[ch-'a'] }

	var sb strings.Builder
	sb.WriteString(strings.Repeat("0", C('z')))                              // 0
	sb.WriteString(strings.Repeat("1", C('o')-C('z')-C('w')-C('u')))         // 1
	sb.WriteString(strings.Repeat("2", C('w')))                              // 2
	sb.WriteString(strings.Repeat("3", C('h')-C('g')))                       // 3
	sb.WriteString(strings.Repeat("4", C('u')))                              // 4
	sb.WriteString(strings.Repeat("5", C('f')-C('u')))                       // 5
	sb.WriteString(strings.Repeat("6", C('x')))                              // 6
	sb.WriteString(strings.Repeat("7", C('s')-C('x')))                       // 7
	sb.WriteString(strings.Repeat("8", C('g')))                              // 8
	sb.WriteString(strings.Repeat("9", C('i')-C('x')-C('g')-C('f')+C('u')))  // 9
	return sb.String()
}
