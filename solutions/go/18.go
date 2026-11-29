// 18. 4Sum
package sol

import "sort"

// 排序后双层循环 + 双指针，用 map 去重（忠实还原 Python）
func fourSum(nums []int, target int) [][]int {
    sort.Ints(nums)
    n := len(nums)
    res := [][]int{}
    resSet := map[[4]int]bool{}
    for i := 0; i < n-1; i++ {
        if i > 0 && nums[i] == nums[i-1] {
            continue // 跳过重复元素
        }
        for j := i + 1; j < n; j++ {
            l, r := j+1, n-1
            for l < r {
                sm := nums[i] + nums[j] + nums[l] + nums[r]
                if sm < target {
                    l++
                } else if sm > target {
                    r--
                } else {
                    t := [4]int{nums[i], nums[j], nums[l], nums[r]}
                    if !resSet[t] {
                        resSet[t] = true
                        res = append(res, []int{nums[i], nums[j], nums[l], nums[r]})
                    }
                    l++
                    r--
                }
            }
        }
    }
    return res
}
