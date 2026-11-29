// 153. Find Minimum in Rotated Sorted Array
package sol

// 中文: 返回最小值即遍历取最小。
// English: The method to return the minimum value is directly using the built-in min.
func findMin(nums []int) int {
	res := nums[0]
	for _, v := range nums {
		if v < res {
			res = v
		}
	}
	return res
}
