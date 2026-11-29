// 1071. Greatest Common Divisor of Strings
package sol

// 寻找两个字符串最大公约数的函数（忠实还原 Python 的递归逻辑）
func gcdOfStrings(str1 string, str2 string) string {
	if len(str1) == len(str2) {
		// 长度相同：返回两者中相等的那个或空字符串
		if str1 == str2 {
			return str1
		}
		return ""
	}
	// 若 str1 比 str2 长，交换两者位置以便处理
	if len(str1) > len(str2) {
		str1, str2 = str2, str1
	}
	// 检查前缀是否匹配，递归处理剩余部分；不匹配返回空字符串
	if str1[:len(str2)] == str2 {
		return gcdOfStrings(str1[len(str2):], str2)
	}
	return ""
}
