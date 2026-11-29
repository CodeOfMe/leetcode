// 890. Find and Replace Pattern
package sol

func findAndReplacePattern(words []string, pattern string) []string {
	res := []string{}
	for _, w := range words {
		mp12 := map[byte]byte{}
		mp21 := map[byte]byte{}
		match := true
		for i := 0; i < len(pattern); i++ { // zip(w, pattern)
			c1, c2 := w[i], pattern[i]
			if v, ok := mp12[c1]; ok && v != c2 {
				match = false
				break
			}
			if v, ok := mp21[c2]; ok && v != c1 {
				match = false
				break
			}
			mp12[c1] = c2
			mp21[c2] = c1
		}
		if match {
			res = append(res, w)
		}
	}
	return res
}
