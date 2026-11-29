// 485. Max Consecutive Ones
package sol

// cons[0] 当前最大长度，cons[1] 当前连续 1 的长度
func findMaxConsecutiveOnes(nums []int) int {
	cons := [2]int{0, 0}
	for _, num := range nums {
		if num == 1 {
			cons[1] += 1
		} else {
			cons[1] = 0
		}
		if cons[1] > cons[0] {
			cons[0] = cons[1]
		}
	}
	return cons[0]
}
