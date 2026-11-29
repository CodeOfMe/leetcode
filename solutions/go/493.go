// 493. Reverse Pairs
package sol

import "sort"

func reversePairs(nums []int) int {
    // 分治合并并统计逆序对：对每个 r in right，
    // add = len(left) - sort.SearchInts(left, 2*r)，add 为 0 即停止。
    res := 0
    var merge func([]int) []int
    merge = func(nums []int) []int {
        if len(nums) <= 1 {
            return nums
        }
        mid := len(nums) / 2
        left := merge(nums[:mid])
        right := merge(nums[mid:])

        for _, r := range right {
            add := len(left) - sort.SearchInts(left, 2*r)
            if add == 0 {
                break
            }
            res += add
        }
        out := append(append([]int{}, left...), right...)
        sort.Ints(out)
        return out
    }
    merge(nums)
    return res
}
