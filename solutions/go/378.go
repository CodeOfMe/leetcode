// 378. Kth Smallest Element in a Sorted Matrix
package sol

import "sort"

// 忠实还原 Python：展平成一维，排序后取第 k-1 个元素
func kthSmallest(matrix [][]int, k int) int {
    var flat []int
    for _, row := range matrix {
        flat = append(flat, row...)
    }
    sort.Ints(flat)
    return flat[k-1]
}
