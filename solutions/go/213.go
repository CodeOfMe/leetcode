// 213. House Robber II
package sol

// dp 对一段线性房屋做"打家劫舍"DP（原地修改传入副本）
func dp(nums []int) int {
	n := len(nums)
	if n <= 2 {
		mx := 0
		for _, v := range nums {
			if v > mx {
				mx = v
			}
		}
		return mx // max(nums or [0])
	}
	nums[2] += nums[0]
	for i := 3; i < n; i++ {
		// 当前房屋加上前两个或前三个房屋中较大的抢劫金额
		m := nums[i-2]
		if nums[i-3] > m {
			m = nums[i-3]
		}
		nums[i] += m
	}
	if nums[n-1] > nums[n-2] {
		return nums[n-1]
	}
	return nums[n-2]
}

func rob(nums []int) int {
	if len(nums) == 1 {
		return nums[0]
	}
	// dp(nums[:-1]) 与 dp(nums[1:])，各自在副本上计算
	a := append([]int{}, nums[:len(nums)-1]...)
	b := append([]int{}, nums[1:]...)
	r1 := dp(a)
	r2 := dp(b)
	if r1 > r2 {
		return r1
	}
	return r2
}
