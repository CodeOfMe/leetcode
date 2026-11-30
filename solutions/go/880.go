// 880. Decoded String at Index
package sol

// 解码字符串 s 中的第 K 个字符。
// 维护编码串前缀解码后的总长度 l，一旦 l >= K 就回溯：
// 先弹出末尾的数字（把 l 除回去），再 K %= l 定位到当前段内的位置；
// 若 K 归零则栈顶字母即答案，否则弹掉该字母并把 l 减 1。
func decodeAtIndex(s string, K int) string {
	var l int64 = 0
	var k int64 = int64(K)
	stack := []byte{}
	for i := 0; i < len(s); i++ {
		c := s[i]
		if c >= '0' && c <= '9' {
			l = l * int64(c-'0') // 数字：扩展当前总长度
		} else {
			l += 1 // 字母：长度加 1
		}
		stack = append(stack, c)
		for l >= k {
			// 弹出末尾的数字，把长度除回去
			for len(stack) > 0 && stack[len(stack)-1] >= '0' && stack[len(stack)-1] <= '9' {
				l /= int64(stack[len(stack)-1] - '0')
				stack = stack[:len(stack)-1]
			}
			k %= l
			if k == 0 { // 栈顶字母即答案
				return string([]byte{stack[len(stack)-1]})
			}
			l -= 1
			stack = stack[:len(stack)-1] // 弹掉该字母
		}
	}
	return ""
}
