// 29. Divide Two Integers
package sol
import "math"

// 用二进制左移做快速减法实现除法，最后钳制到 32 位范围
func divide(dividend int, divisor int) int {
	// 判断结果正负号
	positive := (dividend < 0) == (divisor < 0)
	a, b, res := abs(dividend), abs(divisor), 0

	for a >= b {
		temp, i := b, 1
		// 快速减法：temp 不断左移倍增
		for a >= temp {
			a -= temp
			res += i
			i <<= 1
			temp <<= 1
		}
	}

	if !positive {
		res = -res
	}

	// 钳制到 [-2^31, 2^31-1]，溢出时按 LeetCode 约定返回 MaxInt32
	if res < math.MinInt32 {
		return math.MaxInt32
	}
	if res > math.MaxInt32 {
		return math.MaxInt32
	}
	return res
}

func abs(x int) int {
	if x < 0 {
		return -x
	}
	return x
}
