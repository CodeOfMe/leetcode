// 15. 3Sum
package sol

import "sort"

// 排序后双指针，配合去重集合避免重复三元组（忠实还原 Python）
func threeSum(nums []int) [][]int {
    sort.Ints(nums)
    n := len(nums)
    res := [][]int{}
    resSet := map[[3]int]bool{}
    for i := 0; i+2 < n; i++ {
        l, r := i+1, n-1
        for l < r {
            sm := nums[i] + nums[l] + nums[r]
            if sm < 0 {
                l++
            } else if sm > 0 {
                r--
            } else {
                t := [3]int{nums[i], nums[l], nums[r]}
                if !resSet[t] {
                    resSet[t] = true
                    res = append(res, []int{nums[i], nums[l], nums[r]})
                }
                l++
                r--
            }
        }
    }
    return res
}
