// 80. Remove Duplicates from Sorted Array II
package sol

// 允许每个值最多重复两次：i 是写指针，j 是读指针。
func removeDuplicates(nums []int) int {
    i := 2
    for j := 2; j < len(nums); j++ {
        if nums[i-2] != nums[j] {
            nums[i] = nums[j]
            i++
        }
    }
    if i < len(nums) {
        return i
    }
    return len(nums)
}
