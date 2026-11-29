// 1052. Grumpy Bookstore Owner
package sol

// maxSatisfied 滑动窗口求愤怒时段变平静后的最大增益
func maxSatisfied(customers []int, grumpy []int, x int) int {
	dif, mx := 0, 0
	for j := 0; j < x; j++ {
		v := customers[j] * grumpy[j]
		dif += v
		mx += v
	}
	for j := x; j < len(grumpy); j++ {
		dif += customers[j]*grumpy[j] - customers[j-x]*grumpy[j-x]
		if dif > mx {
			mx = dif
		}
	}
	base := 0
	for j := range grumpy {
		if grumpy[j] == 0 {
			base += customers[j]
		}
	}
	return base + mx
}
