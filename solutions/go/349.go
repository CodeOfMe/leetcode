// 349. Intersection of Two Arrays
package sol

// intersection 忠实还原 Python 里 list(set(nums1) & set(nums2))：
// 用集合去重 nums1，再遍历 nums2 收集交集（每个值只取一次）。
func intersection(nums1 []int, nums2 []int) []int {
	s1 := make(map[int]bool, len(nums1))
	for _, x := range nums1 {
		s1[x] = true
	}
	seen := make(map[int]bool)
	res := []int{}
	for _, x := range nums2 {
		if s1[x] && !seen[x] {
			seen[x] = true
			res = append(res, x)
		}
	}
	return res
}
