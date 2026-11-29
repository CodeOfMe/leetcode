// 68. Text Justification
package sol

import "strings"

func fullJustify(words []string, maxWidth int) []string {
	// 贪心凑行；非末行两端对齐，末行左对齐
	res := []string{}
	used := 0
	line := []string{}
	for i := 0; i < len(words); i++ {
		w := words[i]
		if len(line) == 0 || len(w)+used+len(line) <= maxWidth {
			used += len(w)
			line = append(line, w)
		} else {
			var buf strings.Builder
			if len(line) == 1 {
				buf.WriteString(line[0])
				buf.WriteString(strings.Repeat(" ", maxWidth-used))
			} else {
				br := (maxWidth - used) / (len(line) - 1)
				extra := (maxWidth - used) % (len(line) - 1)
				buf.WriteString(line[0])
				for k := 1; k < len(line); k++ {
					sp := br
					if k-1 < extra {
						sp++
					}
					buf.WriteString(strings.Repeat(" ", sp))
					buf.WriteString(line[k])
				}
			}
			res = append(res, buf.String())
			used = len(w)
			line = []string{w}
		}
	}
	// 最后一行左对齐
	var buf strings.Builder
	for k, w := range line {
		if k > 0 {
			buf.WriteByte(' ')
		}
		buf.WriteString(w)
	}
	buf.WriteString(strings.Repeat(" ", maxWidth-buf.Len()))
	res = append(res, buf.String())
	return res
}
