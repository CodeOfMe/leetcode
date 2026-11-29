// 1122. Relative Sort Array
package sol

import "sort"

// relativeSortArray 按 arr2 中的相对顺序排 arr1，不在 arr2 中的元素置于末尾并升序。
func relativeSortArray(arr1 []int, arr2 []int) []int {
    // rank 复刻 Python 的 key：在 arr2 中取其索引，否则用 len(arr2)+x
    rank := map[int]int{}
    for i, v := range arr2 {
        rank[v] = i
    }
    key := func(x int) int {
        if r, ok := rank[x]; ok {
            return r
        }
        return len(arr2) + x
    }

    res := append([]int{}, arr1...)
    sort.SliceStable(res, func(i, j int) bool {
        return key(res[i]) < key(res[j])
    })
    return res
}
