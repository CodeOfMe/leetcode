// 137. Single Number II
package sol

// 数学法：(去重和 * 3 - 原和) / 2。结果恒为偶数，整除与 Python // 一致。
func singleNumber(nums []int) int {
    seen := map[int]bool{}
    var sumSet, sumAll int64
    for _, v := range nums {
        sumAll += int64(v)
        if !seen[v] {
            seen[v] = true
            sumSet += int64(v)
        }
    }
    return int((sumSet*3 - sumAll) / 2)
}
