// 27. Remove Element
package sol

// 双指针：把不等于 val 的元素依次前移，返回新长度
func removeElement(nums []int, val int) int {
	i := 0
	for _, num := range nums {
		if num != val {
			nums[i] = num
			i++
		}
	}
	return i
}
