// 26. Remove Duplicates from Sorted Array
package sol

func removeDuplicates(nums []int) int {
	// 逆向遍历，删除相邻相等的元素，返回删除的元素个数（与原 Python 语义一致）
	n := len(nums)
	// 从倒数第二个元素开始向前检查相邻两个元素是否相等，相等则删除该元素
	for i := n - 1; i >= 1; i-- {
		if i < len(nums) && nums[i] == nums[i-1] {
			nums = append(nums[:i], nums[i+1:]...) // 删除索引 i 处的元素
		}
	}
	return n - len(nums) // 返回删除的元素个数
}
