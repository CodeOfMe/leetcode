// 215. Kth Largest Element in an Array
package sol

import "sort"

// Python 用 heapq.nlargest(k, nums)[-1]，即第 k 大；排序后取 nums[n-k] 等价
func findKthLargest(nums []int, k int) int {
    sort.Ints(nums)
    return nums[len(nums)-k]
}
