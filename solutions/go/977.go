// 977. Squares of a Sorted Array
package sol

import "sort"

func sortedSquares(A []int) []int {
    // 每个元素平方后排序
    res := make([]int, len(A))
    for i, x := range A {
        res[i] = x * x
    }
    sort.Ints(res)
    return res
}
