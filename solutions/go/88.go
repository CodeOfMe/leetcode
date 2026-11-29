// 88. Merge Sorted Array
package sol

// 把 nums2 合并进 nums1，nums1 前 m 个元素有效、nums2 前 n 个有效，结果写回 nums1
func merge(nums1 []int, m int, nums2 []int, n int) {
    // 双指针从后向前比较和填充元素
    for m > 0 && n > 0 {
        if nums1[m-1] >= nums2[n-1] {
            nums1[m+n-1] = nums1[m-1]
            m--
        } else {
            nums1[m+n-1] = nums2[n-1]
            n--
        }
    }
    // 把剩余的 nums2 元素填充到 nums1 中
    if n > 0 {
        copy(nums1[:n], nums2[:n])
    }
}
