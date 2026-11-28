// 376. Wiggle Subsequence
package sol

// 摆动子序列：统计相邻差符号交替变化的次数（忽略相等）
func wiggleMaxLength(nums []int) int {
    n := len(nums)
    if n <= 2 {
        if n == 0 {
            return 0
        }
        if n == 1 {
            return 1
        }
        if nums[0] == nums[1] {
            return 1
        }
        return 2
    }
    // inc: 上一次差的方向，1 升 -1 降 0 未确定
    inc := 0
    if nums[0] != nums[1] {
        if nums[0] < nums[1] {
            inc = 1
        } else {
            inc = -1
        }
    }
    cnt := 1
    if inc != 0 {
        cnt = 2
    }
    for i := 2; i < n; i++ {
        dir := 0
        if nums[i-1] < nums[i] {
            dir = 1
        } else {
            dir = -1
        }
        if nums[i-1] != nums[i] && (inc == 0 || inc != dir) {
            inc = dir
            cnt++
        }
    }
    return cnt
}
