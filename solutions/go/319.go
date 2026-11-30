// 319. Bulb Switcher
package sol

import "math"

// bulbSwitch 返回 1..n 中亮着的灯数，即 floor(sqrt(n))
func bulbSwitch(n int) int {
	r := int(math.Sqrt(float64(n)))
	// 修正浮点误差，保证 r 是不超过 n 的最大整数平方根
	for (r+1)*(r+1) <= n {
		r++
	}
	for r*r > n {
		r--
	}
	return r
}
