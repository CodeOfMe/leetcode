// 454. 4Sum II
package sol

// 统计 A+B 所有两数之和的频次，再累加 -(C+D) 在其中的出现次数
func fourSumCount(nums1 []int, nums2 []int, nums3 []int, nums4 []int) int {
	ab := map[int]int{}
	for _, a := range nums1 {
		for _, b := range nums2 {
			ab[a+b]++
		}
	}
	res := 0
	for _, c := range nums3 {
		for _, d := range nums4 {
			res += ab[-c-d]
		}
	}
	return res
}
