// 386. Lexicographical Numbers
package sol

import (
    "fmt"
    "sort"
)

// 忠实还原 Python：把 1..n 按字符串形式排序
func lexicalOrder(n int) []int {
    nums := make([]int, n)
    for i := 0; i < n; i++ {
        nums[i] = i + 1
    }
    sort.Slice(nums, func(i, j int) bool {
        return fmt.Sprintf("%d", nums[i]) < fmt.Sprintf("%d", nums[j])
    })
    return nums
}
