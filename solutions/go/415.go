// 415. Add Strings
package sol

// 从低位到高位逐位相加并处理进位，等价于 Python 把字符串当数值相加后转回字符串。
func addStrings(num1 string, num2 string) string {
	i, j := len(num1)-1, len(num2)-1
	carry := 0
	res := []byte{}
	for i >= 0 || j >= 0 || carry > 0 {
		d := carry
		if i >= 0 {
			d += int(num1[i] - '0')
			i--
		}
		if j >= 0 {
			d += int(num2[j] - '0')
			j--
		}
		res = append(res, byte('0'+d%10))
		carry = d / 10
	}
	// 低位在前，反转成正常顺序
	for a, b := 0, len(res)-1; a < b; a, b = a+1, b-1 {
		res[a], res[b] = res[b], res[a]
	}
	return string(res)
}
