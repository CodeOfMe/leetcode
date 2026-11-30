// 400. Nth Digit of a Number
package sol

import "strconv"

// 按位数分组逐组减去，定位目标数字所在区间，再取出对应位上的字符。
func findNthDigit(n int) int {
	start, size, step := int64(1), int64(1), int64(9)
	nn := int64(n)
	for nn > size*step {
		nn -= size * step
		size++
		step *= 10
		start *= 10
	}
	num := start + (nn-1)/size   // 目标数字本身
	idx := (nn - 1) % size       // 在该数字字符串里的下标
	s := strconv.FormatInt(num, 10)
	return int(s[idx] - '0')
}
