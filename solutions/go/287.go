// 287. Find the Duplicate Number
package sol

// 二分查找：统计落在 (mid, high] 区间内的元素个数，据此压缩区间
func findDuplicate(nums []int) int {
    low, high := 0, len(nums)-1
    for high-low > 1 {
        count := 0
        mid := (high + low) / 2
        for _, k := range nums {
            if mid < k && k <= high {
                count++
            }
        }
        if count > high-mid {
            low = mid
        } else {
            high = mid
        }
    }
    return high
}
