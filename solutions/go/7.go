// 7. Reverse Integer
package sol

func reverse(x int) int {
	// 用 int64 保存反转结果，避免反转过程中溢出 32 位
	sign := int64(1)
	if x < 0 {
		sign = -1
	}
	ax := sign * int64(x) // 先取绝对值，负号最后再乘回去

	var rev int64
	for ax > 0 {
		rev = rev*10 + ax%10 // 逐位反转
		ax /= 10
	}
	reversedX := sign * rev

	// 检查反转后的整数值是否在 32 位有符号整数范围内
	if -2147483648 <= reversedX && reversedX <= 2147483647 {
		return int(reversedX)
	}
	return 0
}
