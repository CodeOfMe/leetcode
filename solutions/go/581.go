// 581. Shortest Unsorted Continuous Subarray
package sol

import "sort"

// findUnsortedSubarray 排序后比较首尾不匹配位置得到未排序子数组长度
func findUnsortedSubarray(nums []int) int {
    arr := make([]int, len(nums))
    copy(arr, nums)
    sort.Ints(arr)

    i := len(arr) - 1
    for i = 0; i < len(arr); i++ {
        if arr[i] != nums[i] {
            break
        }
    }
    j := len(arr) - 1
    for j >= 0 {
        if arr[j] != nums[j] {
            break
        }
        j -= 1
    }
    if i < j {
        return j - i + 1
    }
    return 0
}
