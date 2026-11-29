// 299. Bulls and Cows
package sol

import "fmt"

func getHint(secret string, guess string) string {
	// 用两个计数器分别记录 secret/guess 中未匹配的数字，一次遍历统计 bulls 与 cows
	var s, g [10]int
	a, b := 0, 0
	for i := 0; i < len(secret); i++ {
		ds := int(secret[i] - '0')
		dg := int(guess[i] - '0')
		if ds == dg {
			a++
			continue
		}
		if s[dg] > 0 {
			b++
			s[dg]--
			g[dg]++
		}
		if g[ds] > 0 {
			b++
			g[ds]--
			s[ds]++
		}
	}
	return fmt.Sprintf("%dA%dB", a, b)
}
