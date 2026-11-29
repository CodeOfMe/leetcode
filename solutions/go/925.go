// 925. Long Pressed Name
package sol

// isLongPressedName 判断 typed 是否为 name 的长按变形
func isLongPressedName(name string, typed string) bool {
	pre := byte(0)      // 前一个字符
	i := 0              // name 索引
	for p := 0; p < len(typed); p++ {
		c := typed[p]
		if i < len(name) && c == name[i] {
			pre = name[i]
			i++ // 与 name 当前字符匹配，前进
		} else if c != pre {
			return false // 与长按的前一字符也不同
		}
	}
	return i == len(name) // name 是否已全部匹配
}
