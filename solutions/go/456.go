// 456. 132 Pattern
package sol

// 逆序遍历，单调栈维护 s3（被弹出的最大值），当前元素小于 s3 即找到 132 模式
func find132pattern(nums []int) bool {
	stack := []int{}
	s3 := int64(-1) << 62
	for i := len(nums) - 1; i >= 0; i-- {
		x := int64(nums[i])
		if x < s3 {
			return true
		}
		for len(stack) > 0 && int64(stack[len(stack)-1]) < x {
			s3 = int64(stack[len(stack)-1])
			stack = stack[:len(stack)-1]
		}
		stack = append(stack, nums[i])
	}
	return false
}
