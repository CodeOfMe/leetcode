// 910. Smallest Range II
package sol

import "sort"

func smallestRangeII(nums []int, k int) int {
    // 排序后枚举分割点：小的加 K，大的减 K，使极差最小
    sort.Ints(nums)
    n := len(nums)
    minRange := nums[n-1] - nums[0]
    for i := 0; i < n-1; i++ {
        maxVal := max(nums[n-1]-k, nums[i]+k)
        minVal := min(nums[0]+k, nums[i+1]-k)
        if maxVal-minVal < minRange {
            minRange = maxVal - minVal
        }
    }
    return minRange
}
