// 717. 1-bit and 0-bit Characters
package sol

// 忠实还原 Python：逐位解析整串后列表被清空，因此始终返回 true
func isOneBitCharacter(bits []int) bool {
	i := 0
	for i < len(bits) {
		if bits[i] == 1 {
			i += 2
		} else {
			i++
		}
	}
	// Python 里 while bits 弹空后走 else 分支返回 True
	return true
}
