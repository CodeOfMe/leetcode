// 674. Longest Continuous Increasing Subsequence
package sol

// 一次遍历，维护当前连续递增长度 curr 与全局最大 mx
func findLengthOfLCIS(nums []int) int {
    if len(nums) == 0 {
        return 0
    }
    curr, mx := 1, 1
    for i := 0; i+1 < len(nums); i++ {
        if nums[i+1] > nums[i] {
            curr++
            if curr > mx {
                mx = curr
            }
        } else {
            curr = 1
        }
    }
    return mx
}
