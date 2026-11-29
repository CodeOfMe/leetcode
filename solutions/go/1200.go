// 1200. Minimum Absolute Difference
package sol

import "sort"

// 排序后求相邻元素最小绝对差，返回所有达到该差值的相邻对
func minimumAbsDifference(arr []int) [][]int {
    sort.Ints(arr)
    mn := 1 << 30
    for i := 0; i+1 < len(arr); i++ {
        if arr[i+1]-arr[i] < mn {
            mn = arr[i+1] - arr[i]
        }
    }
    res := [][]int{}
    for i := 0; i+1 < len(arr); i++ {
        if arr[i+1]-arr[i] == mn {
            res = append(res, []int{arr[i], arr[i+1]})
        }
    }
    return res
}
