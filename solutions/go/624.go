// 624. Maximum Distance in Arrays
package sol

import "sort"

func maxDistance(arrays [][]int) int {
    // 首先按照每个数组的第一个元素进行排序
    sort.Slice(arrays, func(i, j int) bool { return arrays[i][0] < arrays[j][0] })

    // 计算以第一个数组为基准的最大距离：最后一个数组的最后一个元素减去第一个数组的第一个元素
    d1 := arrays[1][len(arrays[1])-1]
    for i := 2; i < len(arrays); i++ {
        if arrays[i][len(arrays[i])-1] > d1 {
            d1 = arrays[i][len(arrays[i])-1]
        }
    }
    d1 -= arrays[0][0]

    // 再次对数组进行排序，这次按照每个数组的最后一个元素进行排序
    sort.Slice(arrays, func(i, j int) bool {
        return arrays[i][len(arrays[i])-1] < arrays[j][len(arrays[j])-1]
    })

    // 计算以最后一个数组为基准的最大距离：最后一个数组的最后一个元素减去第一个数组的第一个元素
    minFirst := arrays[0][0]
    for i := 1; i+1 < len(arrays); i++ {
        if arrays[i][0] < minFirst {
            minFirst = arrays[i][0]
        }
    }
    d2 := arrays[len(arrays)-1][len(arrays[len(arrays)-1])-1] - minFirst

    // 返回两个最大距离中的较大值
    if d1 > d2 {
        return d1
    }
    return d2
}
