// 973. K Closest Points to Origin
package sol

import "sort"

func kClosest(points [][]int, k int) [][]int {
    // 按到原点距离平方排序后取前 k 个点
    sort.Slice(points, func(i, j int) bool {
        a, b := points[i], points[j]
        return a[0]*a[0]+a[1]*a[1] < b[0]*b[0]+b[1]*b[1]
    })
    return points[:k]
}
