// 330. Patching Array
package sol

// minPatches 贪心求最少补丁数：miss 表示当前无法覆盖的最小值，能覆盖 [1, miss)
func minPatches(nums []int, n int) int {
	var miss int64 = 1 // 当前缺失的目标值
	added, i := 0, 0
	// 当缺失值小于等于目标值时，继续循环
	for miss <= int64(n) {
		if i < len(nums) && int64(nums[i]) <= miss {
			// 当前数字可以覆盖到 miss，扩展覆盖范围并前进索引
			miss += int64(nums[i])
			i++
		} else {
			// 否则添加补丁 miss，覆盖范围翻倍
			miss *= 2
			added++
		}
	}
	return added
}
