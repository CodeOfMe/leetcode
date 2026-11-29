// 482. License Key Formatting
package sol

import "strings"

// 去掉 '-'，转大写并反转，再每 K 个字符插入 '-'，最后再反转回来
func licenseKeyFormatting(S string, K int) string {
	var b strings.Builder
	for _, c := range S {
		if c != '-' {
			if c >= 'a' && c <= 'z' {
				c = c - 'a' + 'A'
			}
			b.WriteRune(c)
		}
	}
	t := []byte(b.String())
	// 反转 t（对应 Python 的 [::-1]）
	for i, j := 0, len(t)-1; i < j; i, j = i+1, j-1 {
		t[i], t[j] = t[j], t[i]
	}
	var out []byte
	for i := 0; i < len(t); i += K {
		if i != 0 {
			out = append(out, '-')
		}
		end := i + K
		if end > len(t) {
			end = len(t)
		}
		out = append(out, t[i:end]...)
	}
	// 反转回来
	for i, j := 0, len(out)-1; i < j; i, j = i+1, j-1 {
		out[i], out[j] = out[j], out[i]
	}
	return string(out)
}
