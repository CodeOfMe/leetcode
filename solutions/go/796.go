// 796. Rotate String
package sol

func rotateString(s string, t string) bool {
	// 枚举所有旋转后的字符串，看是否有某个等于目标串。
	for i := 0; i < len(s); i++ {
		if s[i:]+s[:i] == t {
			return true
		}
	}
	return false
}
