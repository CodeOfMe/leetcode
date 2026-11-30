// 283. Move Zeroes
package sol

// 把所有 0 移到末尾，非零元素保持原有相对顺序（与原 Python 结果等价）
func moveZeroes(nums []int) {
	write := 0
	for i := 0; i < len(nums); i++ {
		if nums[i] != 0 {
			nums[write] = nums[i]
			write++
		}
	}
	for write < len(nums) {
		nums[write] = 0
		write++
	}
}
