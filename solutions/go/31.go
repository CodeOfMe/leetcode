// 31. Next Permutation
package sol
import "sort"

// 从后向前找第一个可比位置 l，再找比它大的最右元素 r 交换，剩余部分排序
func nextPermutation(nums []int) {
	perm := false
	l := len(nums) - 2

	for l >= 0 {
		r := len(nums) - 1
		// 找比 nums[l] 大的最右元素
		for l < r && nums[r] <= nums[l] {
			r--
		}

		if r <= l {
			l--
		} else {
			// 交换 l 与 r，并把 l+1 之后的部分排序得到下一个排列
			nums[l], nums[r] = nums[r], nums[l]
			sort.Ints(nums[l+1:])
			perm = true
			break
		}
	}

	if !perm {
		sort.Ints(nums)
	}
}
