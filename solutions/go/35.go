// 35. Search Insert Position
package sol
import "sort"

// 用二分找到 target 应插入的位置，保持序列有序
func searchInsert(nums []int, target int) int {
	return sort.Search(len(nums), func(i int) bool { return nums[i] >= target })
}
