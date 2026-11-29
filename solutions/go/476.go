// 476. Number Complement
package sol

// 计算 num 二进制表示（去掉前导 0）中每一位取反后的值，等价于与全 1 掩码异或
func findComplement(num int) int {
	var mask uint32 = 0
	v := uint32(num)
	for v > 0 {
		mask = (mask << 1) | 1
		v >>= 1
	}
	return int(uint32(num) ^ mask)
}
