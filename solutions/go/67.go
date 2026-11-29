// 67. Add Binary
package sol

func addBinary(a string, b string) string {
	// 从右往左逐位相加并记录进位
	var res []byte
	i, j, carry := len(a)-1, len(b)-1, 0
	for i >= 0 || j >= 0 || carry > 0 {
		x, y := 0, 0
		if i >= 0 {
			x = int(a[i] - '0')
			i--
		}
		if j >= 0 {
			y = int(b[j] - '0')
			j--
		}
		s := x + y + carry
		res = append(res, byte('0'+s%2))
		carry = s / 2
	}
	// 反转
	for l, r := 0, len(res)-1; l < r; l, r = l+1, r-1 {
		res[l], res[r] = res[r], res[l]
	}
	return string(res)
}
