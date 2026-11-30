// 525. Contiguous Array
package sol

// 在只含 0 和 1 的数组里，找含相同数量 0 和 1 的最长连续子数组。
// 把 0 记为 -1、1 记为 +1，前缀和相同的两处之间 0/1 数量相等。
func findMaxLength(nums []int) int {
    ind := map[int]int{0: -1} // 前缀和 -> 首次出现的下标
    res, sm := 0, 0
    for i, num := range nums {
        if num == 1 {
            sm++
        } else {
            sm--
        }
        if j, ok := ind[sm]; ok {
            if i-j > res {
                res = i - j
            }
        } else {
            ind[sm] = i
        }
    }
    return res
}
