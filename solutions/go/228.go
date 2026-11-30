// 228. Summary Ranges
package sol

import "fmt"

// 用 [start,end] 维护一个连续区间，断开时结算，末尾再结算一次
func summaryRanges(nums []int) []string {
    res := []string{}
    if len(nums) == 0 {
        return res
    }
    s0 := int64(nums[0])
    var s1 int64
    has1 := false
    fmtStr := func() string {
        if has1 {
            return fmt.Sprintf("%d->%d", s0, s1)
        }
        return fmt.Sprintf("%d", s0)
    }
    for i, num := range nums {
        n := int64(num)
        if i > 0 && int64(nums[i-1]) == n-1 {
            s1 = n
            has1 = true
        } else if i > 0 {
            res = append(res, fmtStr())
            s0 = n
            has1 = false
        }
        if i == len(nums)-1 {
            res = append(res, fmtStr())
        }
    }
    return res
}
