// 1187. Make Array Strictly Increasing
package sol

import "sort"

// DP：dp[key]=最小交换次数；arr2 排序后用二分查找替换值
func makeArrayIncreasing(arr1 []int, arr2 []int) int {
    sort.Ints(arr2)
    dp := map[int]int{-1: 0} // 初始状态：上一元素 -1，0 次交换

    for _, i := range arr1 {
        tmp := map[int]int{}
        for key, cost := range dp {
            if i > key { // 当前元素直接继承上一状态
                if v, ok := tmp[i]; !ok || cost < v {
                    tmp[i] = cost
                }
            }
            // 用 arr2 中大于 key 的最小值替换当前元素
            loc := sort.Search(len(arr2), func(x int) bool { return arr2[x] > key })
            if loc < len(arr2) {
                v := arr2[loc]
                if cur, ok := tmp[v]; !ok || cost+1 < cur {
                    tmp[v] = cost + 1
                }
            }
        }
        dp = tmp
    }

    if len(dp) == 0 {
        return -1
    }
    res := 1 << 30
    for _, v := range dp {
        if v < res {
            res = v
        }
    }
    return res
}
