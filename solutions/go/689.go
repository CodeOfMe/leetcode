// 689. Maximum Sum of 3 Non-Overlapping Subarrays
package sol

func maxSumOfThreeSubarrays(nums []int, k int) []int {
	n := len(nums)
	single := make([]int, n)
	cur := 0
	for i := 0; i < k-1; i++ {
		cur += nums[i]
	}
	for i := k - 1; i < n; i++ {
		cur += nums[i]
		single[i-k+1] = cur
		cur -= nums[i-k+1]
	}
	// dbl[i] = {两子数组和, 第一个起点, 第二个起点}
	dbl := make([][3]int, n)
	bestSum := single[n-k]
	bestIdx := n - k
	for i := n - k; i >= 2*k; i-- {
		if single[i] >= bestSum {
			bestSum = single[i]
			bestIdx = i
		}
		dbl[i-k] = [3]int{bestSum + single[i-k], i - k, bestIdx}
	}
	sc, sa, sb := dbl[n-2*k][0], dbl[n-2*k][1], dbl[n-2*k][2]
	sm, ra, rb, rc := 0, 0, 0, 0
	for i := n - 2*k; i >= k; i-- {
		if dbl[i][0] >= sc {
			sc, sa, sb = dbl[i][0], dbl[i][1], dbl[i][2]
		}
		if single[i-k]+sc >= sm {
			sm = single[i-k] + sc
			ra, rb, rc = i-k, sa, sb
		}
	}
	return []int{ra, rb, rc}
}
