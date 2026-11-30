// 459. Repeated Substring Pattern
package sol

// 判断字符串能否由某个子串重复构成。
// 遍历候选子串长度 i（从 2 到 len-1），若 len 能被 i 整除则检查 s 是否周期为 i。
func repeatedSubstringPattern(s string) bool {
	length := len(s)
	if length <= 1 {
		return false
	}
	for i := 2; i < length; i++ {
		if length%i != 0 {
			continue
		}
		ok := true
		for j := i; j < length && ok; j++ {
			if s[j] != s[j-i] {
				ok = false
			}
		}
		if ok {
			return true
		}
	}
	return false
}
