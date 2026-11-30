// 258. Add Digits
package sol

// addDigits 反复求各位数字之和，直到结果为一位数为止（忠实还原 Python 的逐位求和循环）。
func addDigits(num int) int {
	for num >= 10 {        // 位数超过一位时继续求和
		sum := 0
		for num > 0 {      // 累加每一位数字
			sum += num % 10
			num /= 10
		}
		num = sum          // 用各位之和替换原数，再次判断
	}
	return num             // 返回最终的一位数
}
