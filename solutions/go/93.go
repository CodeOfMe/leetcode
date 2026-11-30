// 93. Restore IP Addresses
package sol

import "strings"

// state 表示 BFS 的当前状态：cur 为当前正在拼接的段数值，st 为已生成的路径字符串
type state struct {
	cur int
	st  string
}

// 恢复给定字符串为有效的 IP 地址，返回所有可能的有效 IP 地址
func restoreIpAddresses(s string) []string {
	if len(s) > 12 {
		return []string{}
	}

	// 初始状态，当前位置为 0，路径为空字符串
	bfs := []state{{0, ""}}

	for i := 0; i < len(s); i++ {
		var newBfs []state
		c := int(s[i] - '0')
		for _, st := range bfs {
			// 如果当前数字加上新字符后的值小于等于 255，则可以不加点继续拼接
			if st.cur*10+c <= 255 && !(strings.HasSuffix(st.st, "0") && st.cur == 0) {
				newBfs = append(newBfs, state{st.cur*10 + c, st.st + string(rune('0'+c))})
			}
			// 如果路径已非空，添加分隔符开启新的一段
			if st.st != "" {
				newBfs = append(newBfs, state{c, st.st + "." + string(rune('0'+c))})
			}
		}
		bfs = newBfs // 更新队列状态
	}

	res := []string{}
	for _, st := range bfs {
		if strings.Count(st.st, ".") == 3 { // 过滤出有效的 IP 地址（共 4 部分）
			res = append(res, st.st)
		}
	}
	return res
}
