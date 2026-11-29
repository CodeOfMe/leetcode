// 665. Non-decreasing Array
package sol

func isSorted(a []int) bool {
    for i := 0; i+1 < len(a); i++ {
        if a[i] > a[i+1] {
            return false
        }
    }
    return true
}

// 找到首个 nums[i] > nums[i+1]，尝试两种修正，都失败则返回 false
func checkPossibility(nums []int) bool {
    for i := 0; i+1 < len(nums); i++ {
        if nums[i] > nums[i+1] {
            mod1 := append([]int{}, nums...)
            mod2 := append([]int{}, nums...)
            mod1[i] = nums[i+1]
            mod2[i+1] = nums[i]
            if !isSorted(mod1) && !isSorted(mod2) {
                return false
            }
        }
    }
    return true
}
