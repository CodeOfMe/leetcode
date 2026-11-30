// 55. Jump Game
package sol

func canJump(nums []int) bool {
	// i 当前位置，mx 当前能到达的最大索引
	i, mx, n := 0, 0, len(nums)
	for i < n && i <= mx {
		if nums[i]+i >= n-1 {
			return true
		}
		if i+nums[i] > mx {
			mx = i + nums[i]
		}
		i++
	}
	return false
}
