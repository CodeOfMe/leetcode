// 788. Rotated Digits
package sol

import "strconv"

// 统计 [1,N] 中旋转 180 度后变成不同有效数字的个数
func rotatedDigits(N int) int {
	res := 0
	for i := 1; i <= N; i++ {
		iStr := strconv.Itoa(i)
		var tmp []byte
		checkFlag := true
		// 逐字符检查并旋转：3/4/7 不可旋转；0/1/8 不变；2<->5, 6<->9
		for k := 0; k < len(iStr); k++ {
			c := iStr[k]
			switch {
			case c == '3' || c == '4' || c == '7':
				checkFlag = false
			case c == '0' || c == '1' || c == '8':
				tmp = append(tmp, c)
			case c == '2':
				tmp = append(tmp, '5')
			case c == '5':
				tmp = append(tmp, '2')
			case c == '6':
				tmp = append(tmp, '9')
			case c == '9':
				tmp = append(tmp, '6')
			}
			if !checkFlag {
				break
			}
		}
		// 全部可旋转且旋转后与原数字不同才计数
		if checkFlag && iStr != string(tmp) {
			res++
		}
	}
	return res
}
