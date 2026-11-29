// 724. Find Pivot Index
package sol

// 解决寻找数组的“平衡索引”问题
func pivotIndex(nums []int) int {
	// 计算整个数组元素之和
	sm := 0
	for _, v := range nums {
		sm += v
	}

	cur := 0 // 当前累积和

	for i := 0; i < len(nums); i++ {
		// 如果当前累积和等于剩余部分的总和，返回索引i
		if cur == sm-cur-nums[i] {
			return i
		}

		// 更新当前累积和
		cur += nums[i]
	}

	// 如果没有找到平衡索引，则返回-1
	return -1
}
