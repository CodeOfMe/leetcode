// 747. Largest Number At Least Twice of Others
package sol

// 找最大值 mx 及索引，检查其余元素是否都 <= mx/2（用 num*2 <= mx 避免整除）。
// 满足则返回最大值索引，否则 -1。
func dominantIndex(nums []int) int {
    mx, idx := nums[0], 0
    for i := 1; i < len(nums); i++ {
        if nums[i] > mx {
            mx, idx = nums[i], i
        }
    }
    for _, x := range nums {
        if x < mx && x*2 > mx {
            return -1
        }
    }
    return idx
}
