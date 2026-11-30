// 442. Find All Duplicates in an Array
package sol

// 寻找数组中重复的元素：利用原地取反标记。
// 对每个 nums[i]，看 abs(nums[i])-1 位置：若该位置数值 < 0 表示之前已访问过，加入结果；
// 否则把该位置取反，标记为已访问。
func findDuplicates(nums []int) []int {
    out := []int{}
    for i := 0; i < len(nums); i++ {
        v := nums[i]
        if v < 0 {
            v = -v
        }
        if nums[v-1] < 0 {
            out = append(out, v) // 之前已访问过，加入结果
        } else {
            nums[v-1] = -nums[v-1] // 取反标记为已访问
        }
    }
    return out
}
