// 496. Next Greater Element I
package sol

func nextGreaterElement(nums1 []int, nums2 []int) []int {
    // 对 nums1 每个元素在 nums2 中定位后向右找第一个更大者，找不到记 -1。
    pos := map[int]int{}
    for i, v := range nums2 {
        pos[v] = i
    }
    out := make([]int, 0, len(nums1))
    for _, num := range nums1 {
        out = append(out, -1)
        p := pos[num]
        for j := p + 1; j < len(nums2); j++ {
            if nums2[j] > num {
                out[len(out)-1] = nums2[j]
                break
            }
        }
    }
    return out
}
