// 16. 3Sum Closest
package sol

import (
    "math"
    "sort"
)

// 排序后双指针，维护与 target 的最小差值（忠实还原 Python）
func threeSumClosest(nums []int, target int) int {
    res, diff := 0, math.MaxInt32
    sort.Ints(nums)
    n := len(nums)
    for i := 0; i < n; i++ {
        if i > 0 && nums[i] == nums[i-1] {
            continue // 跳过重复元素
        }
        l, r := i+1, n-1
        for l < r {
            sm := nums[i] + nums[l] + nums[r]
            d := sm - target
            if d < 0 {
                d = -d
            }
            if d < diff {
                diff = d
                res = sm
            }
            if sm < target {
                l++
            } else if sm > target {
                r--
            } else {
                return res // 命中 target，直接返回
            }
        }
    }
    return res
}
